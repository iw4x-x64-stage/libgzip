// Copyright (c) the IW4x authors (see the AUTHORS file).
// SPDX-License-Identifier: GPL-3.0-only WITH AdditionRef-IW4x-Exception-1.1

#pragma once

#include <format>
#include <utility>   // forward()
#include <concepts>  // derived_from
#include <exception> // exception
#include <stdexcept> // logic_error, invalid_argument, runtime_error, etc

#include <libdeflate/types.hxx>

namespace gzip
{
  // Standard exception with the message formatted from the arguments, for
  // example:
  //
  // throw invalid_argument ("invalid compression method {}", m);
  //
  // Note that an alias below doesn't match the std:: exception that the
  // standard library throws. So catch the std:: type unless only we can
  // throw it.
  //
  template <std::derived_from<std::exception> E>
  class formattable_exception: public E
  {
  public:
    template <std::formattable<char>... A>
    explicit
    formattable_exception (std::format_string<A...> f, A&&... a)
      : E (std::format (f, std::forward<A> (a)...)) {}
  };

  using logic_error      = formattable_exception<std::logic_error>;
  using invalid_argument = formattable_exception<std::invalid_argument>;
  using domain_error     = formattable_exception<std::domain_error>;
  using length_error     = formattable_exception<std::length_error>;
  using out_of_range     = formattable_exception<std::out_of_range>;
  using runtime_error    = formattable_exception<std::runtime_error>;
  using range_error      = formattable_exception<std::range_error>;
  using overflow_error   = formattable_exception<std::overflow_error>;
  using underflow_error  = formattable_exception<std::underflow_error>;

  // Invalid gzip data, with the description of the fault as the message.
  // The decompressor also reports the faults that libdeflate finds in the
  // deflate data of a member with it, so that a caller only has one
  // exception to handle. For example:
  //
  // throw invalid_data ("invalid compression method {}", m);
  //
  // Note that the class has only inline members and so isn't exported (see
  // export.hxx for the reason).
  //
  class invalid_data: public invalid_argument
  {
  public:
    using formattable_exception::formattable_exception;
  };

  // Number of bytes that a step of the compressor or decompressor took from
  // its input and wrote to its output. We reuse libdeflate's type, which
  // lets the same code drive the compressors and decompressors of both
  // libraries.
  //
  using deflate::progress;
}
