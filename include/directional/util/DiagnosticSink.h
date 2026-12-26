// This file is part of Directional, a library for directional field processing.
// Copyright (C) 2025 Amir Vaxman <avaxman@gmail.com>
//
// This Source Code Form is subject to the terms of the Mozilla Public License
// v. 2.0. If a copy of the MPL was not distributed with this file, You can
// obtain one at http://mozilla.org/MPL/2.0/.

#pragma once

#ifndef DIRECTIONAL_UTIL_DIAGNOSTIC_SINK_H
#define DIRECTIONAL_UTIL_DIAGNOSTIC_SINK_H

#include <functional>
#include <ios>
#include <ostream>
#include <sstream>
#include <string_view>

namespace directional {

/** The standard stream that a library diagnostic is written to by default. */
enum class DiagnosticChannel { standard_output, standard_error };

/**
 * Receives the diagnostic text of the library.
 *
 * Calls are serialized across threads, so a sink needs no locking of its own.
 * A sink must not call back into the library. One call carries the text of one
 * diagnostic statement, or the whole text of a DiagnosticScope. A report written
 * by several statements can therefore arrive as several calls, and calls from
 * different threads may interleave between them.
 */
using DiagnosticSink =
    std::function<void(DiagnosticChannel channel, std::string_view text)>;

/**
 * Installs the process-wide diagnostic sink and returns the previous one.
 *
 * The initial sink writes standard-output diagnostics to std::cout and
 * standard-error diagnostics to std::cerr. Passing an empty sink disables
 * diagnostics: the library writes no diagnostic text to any stream. Restore a
 * previous sink by passing the value this function returned.
 *
 * The sink is process-wide and carries no run state, so it cannot change a
 * result. Whether a stage produces diagnostics at all is still chosen per run by
 * its verbose option.
 */
DiagnosticSink set_diagnostic_sink(DiagnosticSink sink);

/**
 * Routes the diagnostics that this thread writes to `sink` while the scope is
 * alive, in place of the process-wide sink. A run that carries its own sink
 * (RemeshOptions::diagnosticSink) opens one on each thread that does its work,
 * so concurrent runs with different sinks each receive only their own text. An
 * empty sink opens nothing, and the text goes to the process-wide sink.
 *
 * The sink must outlive the scope. Scopes nest on a thread, and the innermost
 * non-empty sink receives the text.
 */
class RequestDiagnosticSinkScope {
public:
  explicit RequestDiagnosticSinkScope(const DiagnosticSink &sink);
  RequestDiagnosticSinkScope(const RequestDiagnosticSinkScope &) = delete;
  RequestDiagnosticSinkScope &
  operator=(const RequestDiagnosticSinkScope &) = delete;
  ~RequestDiagnosticSinkScope();

private:
  const DiagnosticSink *previous_;
  bool opened_;
};

class DiagnosticScope;

/**
 * One diagnostic statement, written with operator<< and delivered when the full
 * expression ends. Create one with diagnostic_stdout() or diagnostic_stderr().
 *
 * Inside a live DiagnosticScope on the same thread and channel, the text joins
 * the scope and is delivered with it.
 */
class DiagnosticMessage {
public:
  explicit DiagnosticMessage(DiagnosticChannel channel);
  DiagnosticMessage(const DiagnosticMessage &) = delete;
  DiagnosticMessage &operator=(const DiagnosticMessage &) = delete;
  ~DiagnosticMessage();

  template <typename T> DiagnosticMessage &operator<<(const T &value) {
    if (target_ != nullptr) {
      *target_ << value;
    }
    return *this;
  }

  DiagnosticMessage &operator<<(std::ostream &(*manipulator)(std::ostream &)) {
    if (target_ != nullptr) {
      *target_ << manipulator;
    }
    return *this;
  }

  DiagnosticMessage &operator<<(std::ios_base &(*manipulator)(std::ios_base &)) {
    if (target_ != nullptr) {
      *target_ << manipulator;
    }
    return *this;
  }

private:
  std::ostringstream ownText_;
  std::ostream *target_ = nullptr;
  DiagnosticChannel channel_;
  bool joinedScope_ = false;
};

/** Starts a diagnostic statement on the standard-output channel. */
inline DiagnosticMessage diagnostic_stdout() {
  return DiagnosticMessage(DiagnosticChannel::standard_output);
}

/** Starts a diagnostic statement on the standard-error channel. */
inline DiagnosticMessage diagnostic_stderr() {
  return DiagnosticMessage(DiagnosticChannel::standard_error);
}

/**
 * Groups every diagnostic of one channel that this thread writes while the scope
 * is alive into one sink call. Write the scope's own text through stream(), for
 * example to set a precision that the grouped text inherits.
 *
 * Scopes nest on a thread. The innermost scope of a channel receives the text.
 */
class DiagnosticScope {
public:
  explicit DiagnosticScope(DiagnosticChannel channel);
  DiagnosticScope(const DiagnosticScope &) = delete;
  DiagnosticScope &operator=(const DiagnosticScope &) = delete;
  ~DiagnosticScope();

  std::ostream &stream() { return text_; }

private:
  friend class DiagnosticMessage;

  DiagnosticChannel channel_;
  std::ostringstream text_;
  DiagnosticScope *enclosing_;
};

} // namespace directional

#endif // DIRECTIONAL_UTIL_DIAGNOSTIC_SINK_H
