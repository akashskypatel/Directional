#include <directional/pipeline/RemeshPipeline.h>
#include <directional/util/DiagnosticSink.h>

#include <gtest/gtest.h>

#include <cstdlib>
#include <optional>
#include <string>
#include <string_view>
#include <thread>
#include <utility>
#include <vector>

#if defined(_WIN32)
#include <stdlib.h>
#endif

namespace {

using directional::DiagnosticChannel;
using directional::DiagnosticSink;
using directional::pipeline::RemeshOptions;
using directional::pipeline::RemeshResult;

// Two unit squares, each a separate component, with a constant raw cross field.
struct TwoComponentInput {
  Eigen::MatrixXd vertices;
  Eigen::MatrixXi faces;
  Eigen::MatrixXd rawField;
};

TwoComponentInput two_component_input() {
  TwoComponentInput input;
  input.vertices.resize(8, 3);
  input.vertices << 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 1.0, 1.0, 0.0, 0.0, 1.0, 0.0,
      3.0, 0.0, 0.0, 4.0, 0.0, 0.0, 4.0, 1.0, 0.0, 3.0, 1.0, 0.0;
  input.faces.resize(4, 3);
  input.faces << 0, 1, 2, 0, 2, 3, 4, 5, 6, 4, 6, 7;
  input.rawField.resize(4, 12);
  for (int face = 0; face < 4; ++face) {
    input.rawField.block(face, 0, 1, 12) << 1.0, 0.0, 0.0, 0.0, 1.0, 0.0, -1.0,
        0.0, 0.0, 0.0, -1.0, 0.0;
  }
  return input;
}

// The two-square input has two components, so runs use component-parallel mode.
RemeshOptions base_options() {
  RemeshOptions options;
  options.lengthRatio = 0.2;
  options.integralSeamless = false;
  options.roundSeams = false;
  options.parallelizeComponents = true;
  options.maxComponentThreads = 2;
  return options;
}

RemeshResult remesh(const TwoComponentInput &input,
                    const RemeshOptions &options) {
  return directional::pipeline::remesh_from_raw_cross_field(
      input.vertices, input.faces, input.rawField, options);
}

// Appends each sink call to `texts`. The library serializes sink calls, so the
// vector needs no lock.
DiagnosticSink recording_into(std::vector<std::string> &texts) {
  return [&texts](DiagnosticChannel, std::string_view text) {
    texts.emplace_back(text);
  };
}

// Installs a process-wide sink for one test and restores the previous one.
class ProcessSinkGuard {
public:
  explicit ProcessSinkGuard(DiagnosticSink sink)
      : previous_(directional::set_diagnostic_sink(std::move(sink))) {}
  ProcessSinkGuard(const ProcessSinkGuard &) = delete;
  ProcessSinkGuard &operator=(const ProcessSinkGuard &) = delete;
  ~ProcessSinkGuard() {
    directional::set_diagnostic_sink(std::move(previous_));
  }

private:
  DiagnosticSink previous_;
};

// Sets an environment variable for one test and restores it afterwards.
class EnvironmentVariable {
public:
  EnvironmentVariable(const char *name, const char *value) : name_(name) {
    if (const char *old = std::getenv(name)) {
      previous_ = std::string(old);
    }
    set(value);
  }
  EnvironmentVariable(const EnvironmentVariable &) = delete;
  EnvironmentVariable &operator=(const EnvironmentVariable &) = delete;
  ~EnvironmentVariable() { set(previous_ ? previous_->c_str() : nullptr); }

private:
  void set(const char *value) const {
#if defined(_WIN32)
    _putenv_s(name_, value != nullptr ? value : "");
#else
    if (value != nullptr) {
      setenv(name_, value, 1);
    } else {
      unsetenv(name_);
    }
#endif
  }

  const char *name_;
  std::optional<std::string> previous_;
};

bool contains(const std::vector<std::string> &texts, const std::string &needle) {
  for (const std::string &text : texts) {
    if (text.find(needle) != std::string::npos) {
      return true;
    }
  }
  return false;
}

void expect_same_product(const RemeshResult &expected,
                         const RemeshResult &actual) {
  ASSERT_TRUE(expected.is_produced());
  ASSERT_TRUE(actual.is_produced());
  EXPECT_EQ(expected.product().vertices, actual.product().vertices);
  EXPECT_EQ(expected.product().faces, actual.product().faces);
}

} // namespace

TEST(RequestState, SequentialRunsKeepEachResultIndependentOfTheOthers) {
  const TwoComponentInput input = two_component_input();
  RemeshOptions oneWorker = base_options();
  oneWorker.maxComponentThreads = 1;
  RemeshOptions twoWorkers = base_options();
  RemeshOptions coarse = base_options();
  coarse.lengthRatio = 0.1;

  const RemeshResult baseline = remesh(input, oneWorker);
  const RemeshResult withTwoWorkers = remesh(input, twoWorkers);
  const RemeshResult withCoarse = remesh(input, coarse);
  const RemeshResult afterOthers = remesh(input, oneWorker);
  expect_same_product(baseline, withTwoWorkers);
  expect_same_product(baseline, afterOthers);
  ASSERT_TRUE(withCoarse.is_produced());

  // Reversed order: the other settings first, then the baseline settings.
  const RemeshResult reversedCoarse = remesh(input, coarse);
  const RemeshResult reversedTwoWorkers = remesh(input, twoWorkers);
  const RemeshResult reversedBaseline = remesh(input, oneWorker);
  expect_same_product(withCoarse, reversedCoarse);
  expect_same_product(baseline, reversedTwoWorkers);
  expect_same_product(baseline, reversedBaseline);
}

TEST(RequestState, ConcurrentRunsWithDifferentOptionsEachMatchTheirSoloResult) {
  const TwoComponentInput input = two_component_input();
  RemeshOptions oneWorker = base_options();
  oneWorker.maxComponentThreads = 1;
  RemeshOptions twoWorkers = base_options();

  const RemeshResult soloOneWorker = remesh(input, oneWorker);
  const RemeshResult soloTwoWorkers = remesh(input, twoWorkers);

  for (int round = 0; round < 2; ++round) {
    std::optional<RemeshResult> concurrentSerial;
    std::optional<RemeshResult> concurrentParallel;
    std::thread serialThread(
        [&] { concurrentSerial.emplace(remesh(input, oneWorker)); });
    std::thread parallelThread(
        [&] { concurrentParallel.emplace(remesh(input, twoWorkers)); });
    serialThread.join();
    parallelThread.join();
    ASSERT_TRUE(concurrentSerial.has_value());
    ASSERT_TRUE(concurrentParallel.has_value());
    expect_same_product(soloOneWorker, *concurrentSerial);
    expect_same_product(soloTwoWorkers, *concurrentParallel);
  }
}

TEST(RequestState, ConcurrentRunsRouteDiagnosticsToTheirOwnSinks) {
  const TwoComponentInput input = two_component_input();
  std::vector<std::string> processTexts;
  std::vector<std::string> firstTexts;
  std::vector<std::string> secondTexts;
  const ProcessSinkGuard processSink(recording_into(processTexts));

  RemeshOptions firstOptions = base_options();
  firstOptions.verbose = true;
  firstOptions.maxComponentThreads = 1;
  firstOptions.diagnosticSink = recording_into(firstTexts);
  RemeshOptions secondOptions = base_options();
  secondOptions.verbose = true;
  secondOptions.diagnosticSink = recording_into(secondTexts);

  std::optional<RemeshResult> firstRun;
  std::optional<RemeshResult> secondRun;
  std::thread first([&] { firstRun.emplace(remesh(input, firstOptions)); });
  std::thread second([&] { secondRun.emplace(remesh(input, secondOptions)); });
  first.join();
  second.join();

  ASSERT_TRUE(firstRun.has_value());
  ASSERT_TRUE(secondRun.has_value());
  EXPECT_TRUE(firstRun->is_produced());
  EXPECT_TRUE(secondRun->is_produced());
  EXPECT_TRUE(processTexts.empty())
      << "a run with its own sink wrote to the process-wide sink";
  EXPECT_TRUE(contains(firstTexts, "[Directional::"));
  EXPECT_TRUE(contains(secondTexts, "[Directional::"));
}

TEST(RequestState, RequestSinkScopesKeepEachThreadsStatementsApart) {
  std::vector<std::string> processTexts;
  std::vector<std::string> firstTexts;
  std::vector<std::string> secondTexts;
  const ProcessSinkGuard processSink(recording_into(processTexts));
  const DiagnosticSink firstSink = recording_into(firstTexts);
  const DiagnosticSink secondSink = recording_into(secondTexts);

  std::thread first([&] {
    const directional::RequestDiagnosticSinkScope scope(firstSink);
    for (int i = 0; i < 200; ++i) {
      directional::diagnostic_stdout() << "alpha " << i << '\n';
    }
  });
  std::thread second([&] {
    const directional::RequestDiagnosticSinkScope scope(secondSink);
    for (int i = 0; i < 200; ++i) {
      directional::diagnostic_stdout() << "beta " << i << '\n';
    }
  });
  first.join();
  second.join();

  ASSERT_EQ(200U, firstTexts.size());
  ASSERT_EQ(200U, secondTexts.size());
  for (const std::string &text : firstTexts) {
    EXPECT_EQ(0U, text.find("alpha ")) << text;
  }
  for (const std::string &text : secondTexts) {
    EXPECT_EQ(0U, text.find("beta ")) << text;
  }
  EXPECT_TRUE(processTexts.empty());

  // The scope ends with its block: the innermost open sink is the only one
  // that receives text, and afterwards text returns to the process-wide sink.
  {
    const directional::RequestDiagnosticSinkScope scope(firstSink);
    directional::diagnostic_stdout() << "inner";
  }
  directional::diagnostic_stdout() << "outer";
  ASSERT_EQ(201U, firstTexts.size());
  EXPECT_EQ("inner", firstTexts.back());
  ASSERT_EQ(1U, processTexts.size());
  EXPECT_EQ("outer", processTexts.back());
}

TEST(RequestState, ParallelComponentWorkersReportToTheRequestSink) {
  const TwoComponentInput input = two_component_input();
  std::vector<std::string> processTexts;
  std::vector<std::string> requestTexts;
  const ProcessSinkGuard processSink(recording_into(processTexts));

  RemeshOptions options = base_options();
  options.verbose = true;
  options.diagnosticSink = recording_into(requestTexts);
  const RemeshResult result = remesh(input, options);

  EXPECT_TRUE(result.is_produced());
  EXPECT_EQ(2U, result.diagnostics.componentCount);
  EXPECT_TRUE(processTexts.empty())
      << "a component worker wrote to the process-wide sink";
  EXPECT_FALSE(requestTexts.empty());
}

TEST(RequestState, EnvironmentValuesDoNotChangeResultsOrDiagnostics) {
  // The fragment probe this variable used to switch on was removed. Library
  // code reads no environment, so the value must change nothing observable.
  constexpr const char *kName = "DIRECTIONAL_CP4AB_FRAGMENT_DIAGNOSTICS";
  const TwoComponentInput input = two_component_input();

  for (const int workers : {1, 2}) {
    RemeshOptions options = base_options();
    options.verbose = true;
    options.maxComponentThreads = workers;

    std::vector<std::string> unsetTexts;
    std::vector<std::string> setTexts;
    RemeshOptions unsetOptions = options;
    unsetOptions.diagnosticSink = recording_into(unsetTexts);
    RemeshOptions setOptions = options;
    setOptions.diagnosticSink = recording_into(setTexts);

    std::optional<RemeshResult> unsetRun;
    std::optional<RemeshResult> setRun;
    {
      const EnvironmentVariable unset(kName, nullptr);
      unsetRun.emplace(remesh(input, unsetOptions));
    }
    {
      const EnvironmentVariable set(kName, "1");
      setRun.emplace(remesh(input, setOptions));
    }

    expect_same_product(*unsetRun, *setRun);
    EXPECT_FALSE(unsetTexts.empty());
    EXPECT_FALSE(setTexts.empty());
    EXPECT_FALSE(contains(setTexts, "M3_CP4AB_FRAGMENT_DIAG"));
    EXPECT_FALSE(contains(unsetTexts, "M3_CP4AB_FRAGMENT_DIAG"));
  }
}
