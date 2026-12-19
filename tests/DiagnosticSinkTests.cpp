#include <directional/pipeline/RemeshPipeline.h>
#include <directional/util/DiagnosticSink.h>

#include <gtest/gtest.h>

#include <algorithm>
#include <cstdio>
#include <cstddef>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <iomanip>
#include <regex>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#if defined(_WIN32)
#include <io.h>
#else
#include <unistd.h>
#endif

namespace {

struct Recorded {
  directional::DiagnosticChannel channel;
  std::string text;

  bool operator==(const Recorded &other) const {
    return channel == other.channel && text == other.text;
  }
};

// Sink that appends to a plain vector with no locking. The library must
// serialize its sink calls, so running this under ThreadSanitizer checks that.
directional::DiagnosticSink recording_sink(std::vector<Recorded> &records) {
  return [&records](const directional::DiagnosticChannel channel,
                    const std::string_view text) {
    records.push_back({channel, std::string(text)});
  };
}

// Installs a sink for one test and restores the previous one on scope exit.
class ScopedDiagnosticSink {
public:
  explicit ScopedDiagnosticSink(directional::DiagnosticSink sink)
      : previous_(directional::set_diagnostic_sink(std::move(sink))) {}
  ScopedDiagnosticSink(const ScopedDiagnosticSink &) = delete;
  ScopedDiagnosticSink &operator=(const ScopedDiagnosticSink &) = delete;
  ~ScopedDiagnosticSink() {
    directional::set_diagnostic_sink(std::move(previous_));
  }

private:
  directional::DiagnosticSink previous_;
};

struct GridMesh {
  Eigen::MatrixXd vertices;
  Eigen::MatrixXi faces;
};

// A two-by-two grid of flat triangles: small enough to remesh in milliseconds.
GridMesh make_grid_mesh() {
  GridMesh mesh;
  mesh.vertices.resize(9, 3);
  for (int y = 0; y <= 2; ++y) {
    for (int x = 0; x <= 2; ++x) {
      mesh.vertices.row(y * 3 + x) << x * 0.5, y * 0.5, 0.0;
    }
  }
  mesh.faces.resize(8, 3);
  int face = 0;
  for (int y = 0; y < 2; ++y) {
    for (int x = 0; x < 2; ++x) {
      const int v00 = y * 3 + x;
      mesh.faces.row(face++) << v00, v00 + 1, v00 + 4;
      mesh.faces.row(face++) << v00, v00 + 4, v00 + 3;
    }
  }
  return mesh;
}

// Verbose options make the stages write their diagnostics, so the run is noisy.
directional::pipeline::RemeshOptions verbose_options() {
  directional::pipeline::RemeshOptions options;
  options.verbose = true;
  options.lengthRatio = 0.2;
  options.integralSeamless = false;
  options.roundSeams = false;
  return options;
}

directional::pipeline::RemeshResult run_verbose_remesh() {
  const GridMesh mesh = make_grid_mesh();
  return directional::pipeline::remesh_from_mesh(mesh.vertices, mesh.faces,
                                                  verbose_options());
}

#if defined(_WIN32)
int descriptor_of(std::FILE *file) { return _fileno(file); }
int duplicate_descriptor(const int fd) { return _dup(fd); }
void redirect_descriptor(const int from, const int to) { _dup2(from, to); }
void close_descriptor(const int fd) { _close(fd); }
#else
int descriptor_of(std::FILE *file) { return fileno(file); }
int duplicate_descriptor(const int fd) { return dup(fd); }
void redirect_descriptor(const int from, const int to) { dup2(from, to); }
void close_descriptor(const int fd) { close(fd); }
#endif

// Redirects the process's real file descriptors 1 and 2 into temporary files
// until finish() or destruction. This catches text that reaches the streams
// directly, whatever sink or stream object wrote it.
class StandardStreamCapture {
public:
  StandardStreamCapture()
      : standardOutput_(std::tmpfile()), standardError_(std::tmpfile()) {
    if (standardOutput_ == nullptr || standardError_ == nullptr) {
      throw std::runtime_error("cannot create capture files");
    }
    flush_all();
    savedOutput_ = duplicate_descriptor(1);
    savedError_ = duplicate_descriptor(2);
    redirect_descriptor(descriptor_of(standardOutput_), 1);
    redirect_descriptor(descriptor_of(standardError_), 2);
  }
  StandardStreamCapture(const StandardStreamCapture &) = delete;
  StandardStreamCapture &operator=(const StandardStreamCapture &) = delete;
  ~StandardStreamCapture() { restore(); }

  // Ends the capture and returns what was written to each stream.
  std::pair<std::string, std::string> finish() {
    restore();
    return {read_all(standardOutput_), read_all(standardError_)};
  }

private:
  static void flush_all() {
    std::cout.flush();
    std::cerr.flush();
    std::clog.flush();
    std::fflush(stdout);
    std::fflush(stderr);
  }

  void restore() {
    if (restored_) {
      return;
    }
    flush_all();
    redirect_descriptor(savedOutput_, 1);
    redirect_descriptor(savedError_, 2);
    close_descriptor(savedOutput_);
    close_descriptor(savedError_);
    restored_ = true;
  }

  static std::string read_all(std::FILE *file) {
    std::rewind(file);
    std::string text;
    char buffer[4096];
    std::size_t count = 0;
    while ((count = std::fread(buffer, 1, sizeof buffer, file)) > 0) {
      text.append(buffer, count);
    }
    std::fclose(file);
    return text;
  }

  std::FILE *standardOutput_;
  std::FILE *standardError_;
  int savedOutput_ = -1;
  int savedError_ = -1;
  bool restored_ = false;
};

// Removes comments and string and character literals, keeping line breaks, so
// that a token inside them is not mistaken for code.
std::string strip_comments_and_literals(const std::string &source) {
  std::string code;
  code.reserve(source.size());
  enum class State { Code, LineComment, BlockComment, String, Character };
  State state = State::Code;
  for (std::size_t i = 0; i < source.size(); ++i) {
    const char c = source[i];
    const char next = i + 1 < source.size() ? source[i + 1] : '\0';
    switch (state) {
    case State::Code:
      if (c == '/' && next == '/') {
        state = State::LineComment;
        code += "  ";
        ++i;
      } else if (c == '/' && next == '*') {
        state = State::BlockComment;
        code += "  ";
        ++i;
      } else if (c == '"') {
        state = State::String;
        code += ' ';
      } else if (c == '\'') {
        state = State::Character;
        code += ' ';
      } else {
        code += c;
      }
      break;
    case State::LineComment:
      if (c == '\n') {
        state = State::Code;
        code += '\n';
      } else {
        code += ' ';
      }
      break;
    case State::BlockComment:
      if (c == '*' && next == '/') {
        state = State::Code;
        code += "  ";
        ++i;
      } else {
        code += c == '\n' ? '\n' : ' ';
      }
      break;
    case State::String:
    case State::Character: {
      const char close = state == State::String ? '"' : '\'';
      if (c == '\\') {
        code += "  ";
        ++i;
      } else if (c == close || c == '\n') {
        state = State::Code;
        code += c == '\n' ? '\n' : ' ';
      } else {
        code += ' ';
      }
      break;
    }
    }
  }
  return code;
}

} // namespace

TEST(DiagnosticSink, StatementsAndScopesReachTheInstalledSink) {
  std::vector<Recorded> records;
  const ScopedDiagnosticSink installed(recording_sink(records));

  directional::diagnostic_stdout() << "alpha " << 1;
  directional::diagnostic_stderr() << "beta" << std::endl;
  {
    directional::DiagnosticScope scope(
        directional::DiagnosticChannel::standard_error);
    scope.stream().precision(17);
    // Joins the scope, so it takes the scope's precision and is one call.
    directional::diagnostic_stderr() << 0.1;
    // A different channel inside the scope is its own call.
    directional::diagnostic_stdout() << "gamma";
  }

  const std::vector<Recorded> expected = {
      {directional::DiagnosticChannel::standard_output, "alpha 1"},
      {directional::DiagnosticChannel::standard_error, "beta\n"},
      {directional::DiagnosticChannel::standard_output, "gamma"},
      {directional::DiagnosticChannel::standard_error, "0.10000000000000001"},
  };
  EXPECT_EQ(expected, records);
}

TEST(DiagnosticSink, VerboseRemeshDeliversItsDiagnosticsToTheSink) {
  std::vector<Recorded> records;
  const ScopedDiagnosticSink installed(recording_sink(records));

  const auto result = run_verbose_remesh();

  EXPECT_TRUE(result.is_produced());
  ASSERT_FALSE(records.empty());
  const bool namesStage = std::any_of(
      records.begin(), records.end(), [](const Recorded &record) {
        return record.text.find("[Directional::") != std::string::npos;
      });
  EXPECT_TRUE(namesStage);
}

TEST(DiagnosticSink, DisabledSinkWritesNoTextToStandardStreams) {
  // The same run writes diagnostics when a sink is installed. Without that, an
  // empty capture below would prove nothing.
  std::vector<Recorded> records;
  {
    const ScopedDiagnosticSink installed(recording_sink(records));
    run_verbose_remesh();
  }
  ASSERT_FALSE(records.empty());

  StandardStreamCapture capture;
  {
    const ScopedDiagnosticSink disabled(directional::DiagnosticSink{});
    run_verbose_remesh();
  }
  const auto [standardOutput, standardError] = capture.finish();

  EXPECT_EQ("", standardOutput);
  EXPECT_EQ("", standardError);
}

TEST(DiagnosticSink, ParallelComponentRunDeliversSerializedDiagnostics) {
  Eigen::MatrixXd vertices(8, 3);
  vertices << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 1.0, 1.0, 0.0, 0.0, 1.0, 0.0,
      3.0, 0.0, 0.0, 4.0, 0.0, 0.0, 4.0, 1.0, 0.0, 3.0, 1.0, 0.0;
  Eigen::MatrixXi faces(4, 3);
  faces << 0, 1, 2, 0, 2, 3, 4, 5, 6, 4, 6, 7;
  Eigen::MatrixXd rawField(4, 12);
  for (int face = 0; face < 4; ++face) {
    rawField.block(face, 0, 1, 12) << 1.0, 0.0, 0.0, 0.0, 1.0, 0.0, -1.0, 0.0,
        0.0, 0.0, -1.0, 0.0;
  }

  directional::pipeline::RemeshOptions options = verbose_options();
  options.parallelizeComponents = true;

  std::vector<Recorded> records;
  const ScopedDiagnosticSink installed(recording_sink(records));

  options.maxComponentThreads = 1;
  const auto singleWorker = directional::pipeline::remesh_from_raw_cross_field(
      vertices, faces, rawField, options);
  options.maxComponentThreads = 2;
  const auto twoWorkers = directional::pipeline::remesh_from_raw_cross_field(
      vertices, faces, rawField, options);

  ASSERT_TRUE(singleWorker.is_produced());
  ASSERT_TRUE(twoWorkers.is_produced());
  EXPECT_EQ(2U, twoWorkers.diagnostics.componentCount);
  EXPECT_EQ(singleWorker.product().vertices, twoWorkers.product().vertices);
  EXPECT_EQ(singleWorker.product().faces, twoWorkers.product().faces);
  EXPECT_FALSE(records.empty());
}

namespace {

// Lines of library code under src/ and include/ that match `pattern`, as
// "path:line". The applications under src/cli, src/gui and src/bench are
// outside the library and are exempt, as are the files in `exemptFiles`.
std::vector<std::string>
library_lines_matching(const std::regex &pattern,
                       const std::vector<std::string> &exemptFiles) {
  const std::vector<std::string> exemptPrefixes = {"src/cli/", "src/gui/",
                                                   "src/bench/"};
  const std::filesystem::path root = DIRECTIONAL_SOURCE_ROOT;
  std::vector<std::string> matches;
  for (const char *tree : {"src", "include"}) {
    for (const auto &entry :
         std::filesystem::recursive_directory_iterator(root / tree)) {
      if (!entry.is_regular_file()) {
        continue;
      }
      const std::string relative =
          std::filesystem::relative(entry.path(), root).generic_string();
      const bool exempt =
          std::any_of(exemptPrefixes.begin(), exemptPrefixes.end(),
                      [&](const std::string &prefix) {
                        return relative.rfind(prefix, 0) == 0;
                      }) ||
          std::find(exemptFiles.begin(), exemptFiles.end(), relative) !=
              exemptFiles.end();
      const std::string extension = entry.path().extension().string();
      if (exempt || (extension != ".h" && extension != ".cpp")) {
        continue;
      }

      std::ifstream stream(entry.path());
      std::ostringstream buffer;
      buffer << stream.rdbuf();
      std::istringstream lines(strip_comments_and_literals(buffer.str()));
      std::string line;
      for (int number = 1; std::getline(lines, line); ++number) {
        if (std::regex_search(line, pattern)) {
          matches.push_back(relative + ":" + std::to_string(number));
        }
      }
    }
  }
  return matches;
}

} // namespace

TEST(DiagnosticSink, LibrarySourcesHaveNoDirectStandardWrites) {
  // Exempt by path: the command-line, GUI and benchmark applications, which are
  // outside the library, and the default sink, the one library file that writes
  // to the standard streams. Each exemption is named here and nowhere else.
  const std::regex directWrite(
      R"(\b(cout|cerr|clog|wcout|wcerr|wclog|stdout|stderr|printf|fprintf|vprintf|vfprintf|wprintf|vfwprintf|puts|fputs|putchar|fputc|putc)\b)");

  const std::vector<std::string> violations = library_lines_matching(
      directWrite, {"src/util/DiagnosticSink.cpp"});
  for (const std::string &violation : violations) {
    ADD_FAILURE() << "direct standard-stream write in library code: "
                  << violation;
  }
  EXPECT_TRUE(violations.empty());
}

TEST(LibrarySourceScan, LibrarySourcesReadNoEnvironment) {
  // Exempt by path: the command-line, GUI and benchmark applications, which are
  // outside the library. No library file is exempt. Library code takes every
  // setting from its options, so an environment read is a violation.
  const std::regex environmentRead(
      R"(\b(getenv|secure_getenv|_dupenv_s|_wdupenv_s|environ|_environ|_wenviron|putenv|_putenv|_putenv_s|setenv|unsetenv|GetEnvironmentVariable[AW]?)\b)");

  const std::vector<std::string> violations =
      library_lines_matching(environmentRead, {});
  for (const std::string &violation : violations) {
    ADD_FAILURE() << "environment read in library code: " << violation;
  }
  EXPECT_TRUE(violations.empty());
}
