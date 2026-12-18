#include <directional/util/DiagnosticSink.h>

#include <atomic>
#include <iostream>
#include <mutex>
#include <string>
#include <utility>

namespace directional {

namespace {

// The only library code that names the standard streams. Each call looks the
// stream up again, so a redirected std::cout or std::cerr is honoured.
void write_standard_streams(const DiagnosticChannel channel,
                            const std::string_view text) {
  std::ostream &stream =
      channel == DiagnosticChannel::standard_output ? std::cout : std::cerr;
  stream << text;
}

struct SinkRegistry {
  std::mutex mutex;
  DiagnosticSink sink = write_standard_streams; // guarded by mutex
  std::atomic<bool> enabled{true};
};

SinkRegistry &registry() {
  static SinkRegistry instance;
  return instance;
}

// The request sink open on this thread, or null. Worker threads start with none.
thread_local const DiagnosticSink *requestSink = nullptr;

bool diagnostics_enabled() {
  return requestSink != nullptr ||
         registry().enabled.load(std::memory_order_acquire);
}

void deliver(const DiagnosticChannel channel, const std::string_view text) {
  SinkRegistry &state = registry();
  const std::lock_guard<std::mutex> lock(state.mutex);
  const DiagnosticSink &target =
      requestSink != nullptr ? *requestSink : state.sink;
  if (target) {
    target(channel, text);
  }
}

// The innermost scope open on this thread. Worker threads start with none.
thread_local DiagnosticScope *currentScope = nullptr;

} // namespace

DiagnosticSink set_diagnostic_sink(DiagnosticSink sink) {
  SinkRegistry &state = registry();
  const std::lock_guard<std::mutex> lock(state.mutex);
  std::swap(state.sink, sink);
  state.enabled.store(static_cast<bool>(state.sink), std::memory_order_release);
  return sink;
}

RequestDiagnosticSinkScope::RequestDiagnosticSinkScope(
    const DiagnosticSink &sink)
    : previous_(requestSink), opened_(static_cast<bool>(sink)) {
  if (opened_) {
    requestSink = &sink;
  }
}

RequestDiagnosticSinkScope::~RequestDiagnosticSinkScope() {
  if (opened_) {
    requestSink = previous_;
  }
}

DiagnosticMessage::DiagnosticMessage(const DiagnosticChannel channel)
    : channel_(channel) {
  if (!diagnostics_enabled()) {
    return;
  }
  if (currentScope != nullptr && currentScope->channel_ == channel) {
    target_ = &currentScope->text_;
    joinedScope_ = true;
  } else {
    target_ = &ownText_;
  }
}

DiagnosticMessage::~DiagnosticMessage() {
  if (joinedScope_ || target_ == nullptr) {
    return;
  }
  const std::string text = ownText_.str();
  if (!text.empty()) {
    deliver(channel_, text);
  }
}

DiagnosticScope::DiagnosticScope(const DiagnosticChannel channel)
    : channel_(channel), enclosing_(currentScope) {
  currentScope = this;
}

DiagnosticScope::~DiagnosticScope() {
  currentScope = enclosing_;
  const std::string text = text_.str();
  if (!text.empty()) {
    deliver(channel_, text);
  }
}

} // namespace directional
