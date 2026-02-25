/* Copyright 2025 SICK AG. All rights reserved.
 *
 * Project: GenIStreamC
 * File:    GenIStreamCHelpers.hpp
 * Brief:   GenIStreamC library extensions: C++ programming utilities. */

#ifndef GENISTREAM_C_HELPERS_HPP_INCLUDED
#define GENISTREAM_C_HELPERS_HPP_INCLUDED

/* This file provides a small collection of utilities offered on top of the GenIStreamC library.
 * - The library itself provides pure C interface (refer to its documentation).
 * - Some tasks like error handling or resource lifetime management might lead to verbose
 *   repetitive code in pure C - these utilities are aimed to help with such cases for users
 *   accessing the library from C++ anyway.
 * - Use of the utilities is optional, the GenIStreamC API is fully useable standalone.
 * - The utilities are provided as-is in source code, and are not part of GenIStreamC library itself.
 * - The user is encouraged to use the utilities as-is or modify/extend them as needed.
 * - The introductory example TutorialGenIStreamC.cpp uses these utilities extensively
 *   and briefly explains their purpose.
 * - Not being part of the library, the utilities are not covered by the main library documentation,
 *   they are briefly documented below next to their declarations/definitions. */

#include "GenIStreamC.h"

#include <cassert>
#include <functional>
#include <stdexcept>
#include <string>
#include <vector>

/* The utilities reside in a gscx namespace ("gsc-extensions") */
namespace gscx
{

/* RAII helper to run desired function (such as lambda) upon leaving a scope.
 * Similar to C++'s experimental scope_exit.
 * The clean call should not throw (exceptions will be eaten)! */
class ScopeExit
{
public:
  using ExitCallType = std::function<void()>;

  ScopeExit(ExitCallType exitCall)
    : m_exitCall(exitCall)
    , m_active(true)
  {
    /* Invalid exit call seems as a mistake */
    assert(m_exitCall);
  }

  /* No copy */
  ScopeExit(const ScopeExit&) = delete;
  ScopeExit& operator=(const ScopeExit&) = delete;
  /* Possibly not even move assignment */
  ScopeExit& operator=(ScopeExit&&) = delete;

  /* Move constructor transfers the cleanup task to the new instance. */
  ScopeExit(ScopeExit&& other) noexcept
    : m_exitCall(std::move(other.m_exitCall))
    , m_active(other.m_active)
  {
    /* The original gets released */
    other.m_active = false;
  }

  /* Upon the destruction, the exit call fires, if active */
  ~ScopeExit()
  {
    /* This can be called during stack unwinding, we document the exit call
     * is not expected to throw, we better eat the exception, however it is not good eiter. */
    try
    {
      if (m_active && m_exitCall)
      {
        m_exitCall();
      }
    }
    catch (...)
    {
    }
  }

  /* Allows early release/deactivation of the exit call. */
  void release() { m_active = false; }

  /* Allows re-activation of the exit call after it has been released. */
  void activate() { m_active = true; }

private:
  ExitCallType m_exitCall;
  bool m_active;
};

/* Struct with only purpose to wrap handle-releasing functions for all type
 * of GenIStream handles in uniform-named overloads used by HandleWrapper. */
struct HandleReleaser
{
  static GsRet release(gsc::GsErrorH h, gsc::GsErrorH* pE) { return gsc::gsErrorRelease(h, pE); }

  static GsRet release(gsc::GsStringH h, gsc::GsErrorH* pE) { return gsc::gsStringRelease(h, pE); }

  static GsRet release(gsc::GsDiscoveryH h, gsc::GsErrorH* pE) { return gsc::gsDiscoveryRelease(h, pE); }

  static GsRet release(gsc::GsDiscoveredCameraH h, gsc::GsErrorH* pE) { return gsc::gsDiscoveredCameraRelease(h, pE); }

  static GsRet release(gsc::GsCameraH h, gsc::GsErrorH* pE) { return gsc::gsCameraRelease(h, pE); }

  static GsRet release(gsc::GsParametersH h, gsc::GsErrorH* pE) { return gsc::gsParametersRelease(h, pE); }

  static GsRet release(gsc::GsFrameGrabberH h, gsc::GsErrorH* pE) { return gsc::gsFrameGrabberRelease(h, pE); }

  static GsRet release(gsc::GsGrabResultH h, gsc::GsErrorH* pE) { return gsc::gsGrabResultRelease(h, pE); }

  static GsRet release(gsc::GsFrameH h, gsc::GsErrorH* pE) { return gsc::gsFrameRelease(h, pE); }

  static GsRet release(gsc::GsComponentH h, gsc::GsErrorH* pE) { return gsc::gsComponentRelease(h, pE); }

  static GsRet release(gsc::GsStatisticsH h, gsc::GsErrorH* pE) { return gsc::gsStatisticsRelease(h, pE); }

  static GsRet release(gsc::GsCameraFileH h, gsc::GsErrorH* pE) { return gsc::gsCameraFileRelease(h, pE); }

  static GsRet release(gsc::GsSubscriptionH h, gsc::GsErrorH* pE) { return gsc::gsSubscriptionRelease(h, pE); }

  static GsRet release(gsc::GsStringListH h, gsc::GsErrorH* pE) { return gsc::gsStringListRelease(h, pE); }

  static GsRet release(gsc::GsMemoryBlockH h, gsc::GsErrorH* pE) { return gsc::gsMemoryBlockRelease(h, pE); }
};

/* RAII helper to hold a GenIStream handle and manage its lifetime,
 * releasing the handle upon its own destruction (such as when leaving its scope).
 * Prerequisite: HandleReleaser::release() function/callable overload for given handle type
 * must exist.
 * Relies on ScopeExit, including its move support. */
template <typename Tgshandle>
class HandleWrapper
{
public:
  /* The default constructor creates the wrapper empty, the handle is inserted in it later
   * within the handle creation API call. */
  HandleWrapper()
    : h(GsInvalidH)
    , releaser([this]() { release(); })
  {
  }

  /* Default destructor OK - work happens in the ScopeExit instance. */
  ~HandleWrapper() = default;

  /* No copy or move assignment, same as the ScopeExit we use under the hood */
  HandleWrapper(const HandleWrapper&) = delete;
  HandleWrapper& operator=(const HandleWrapper&) = delete;

  HandleWrapper& operator=(HandleWrapper&& other)
  {
    h = other.h;
    releaser.activate();
    /* Prevent double release. */
    other.h = GsInvalidH;
    other.releaser.release();
    return *this;
  }

  /* Since h is a raw pointer, we need to implement a non-default move constructor. */
  HandleWrapper(HandleWrapper&& other) noexcept
    : h(other.h)
    , releaser([this]() { release(); })
  {
    /* Prevent double release. */
    other.h = GsInvalidH;
    other.releaser.release();
  }

  /* The cast operator allows seemless use in place of the handle itself, within the C API calls. */
  operator Tgshandle() { return h; }

  /* Direct access to the raw handle. */
  Tgshandle get() { return h; }

  /* Provides pointer to the underlying handle, the intention is to pass this to the GenIStream
   * C API calls which create given handle type (such calls always store the handle upon success
   * to the location specified by corresponding handle pointer). */
  Tgshandle* ptr()
  {
    /* Using this function when the wrapper holds a valid handle seems always to be a mistake,
     * it would allow to override the previous handle without releasing it -> at least assert. */
    assert(h == GsInvalidH);
    return &h;
  }

  /* Explicit release of the handle - calls the release function and resets the handle variable,
   * making the wrapper ready for reuse. */
  void release() noexcept
  {
    if (h != GsInvalidH)
    {
      /* The HandleReleaser::release() typed for each handle type is prerequisite of this template.
       * It is assumed that we should not throw (this can be called during stack unwinding)
       * and there is not much we can do if the release function reports an error -> ignore it. */
      HandleReleaser::release(h, GsIgnoreErrorInfo);
    }
    h = GsInvalidH;
  }

protected:
  /* Handle being wrapped. */
  Tgshandle h;

private:
  /* The actual handle releaser instance. */
  ScopeExit releaser;
};

/* The individual HandleWrapper instances for different handle types,
 * note that each of them relies on existence of the their required 
 * HandleReleaser::release() overloads (above). */
using Error = HandleWrapper<gsc::GsErrorH>;
using Discovery = HandleWrapper<gsc::GsDiscoveryH>;
using DiscoveredCamera = HandleWrapper<gsc::GsDiscoveredCameraH>;
using Camera = HandleWrapper<gsc::GsCameraH>;
using Parameters = HandleWrapper<gsc::GsParametersH>;
using FrameGrabber = HandleWrapper<gsc::GsFrameGrabberH>;
using GrabResult = HandleWrapper<gsc::GsGrabResultH>;
using Frame = HandleWrapper<gsc::GsFrameH>;
using Component = HandleWrapper<gsc::GsComponentH>;
using Statistics = HandleWrapper<gsc::GsStatisticsH>;
using CameraFile = HandleWrapper<gsc::GsCameraFileH>;
using Subscription = HandleWrapper<gsc::GsSubscriptionH>;
using MemoryBlock = HandleWrapper<gsc::GsMemoryBlockH>;

/* String & StringList provide on top of the usual functionality also
 * direct access to the string(s). */
class String : public HandleWrapper<gsc::GsStringH>
{
public:
  /* Access the content as std::string.
   * The c_str() version for now deliberately ignored, because the returned pointer would
   * anyway have limited lifetime (limited by the handle itself). */
  std::string str()
  {
    const char* cstr = gsStringCstr(h, GsIgnoreErrorInfo);
    if (cstr == nullptr) /* (extra safety, unexpected) */
    {
      /* Use empty string as error fallback - what else?  */
      return std::string();
    }
    return cstr;
  }
};

class StringList : public HandleWrapper<gsc::GsStringListH>
{
public:
  std::vector<std::string> strs()
  {
    auto size = gsStringListGetSize(h, GsIgnoreErrorInfo);
    std::vector<std::string> strList;
    for (size_t i = 0; i < size; ++i)
    {
      const char* cstr = gsStringListGetCstr(h, i, GsIgnoreErrorInfo);
      if (cstr == nullptr) /* (extra safety, unexpected) */
      {
        /* Use empty string as error fallback (similar as in String wrapper) - what else?  */
        strList.emplace_back(std::string());
      }
      else
      {
        strList.emplace_back(cstr);
      }
    }
    return strList;
  }
};

/* Struct with only purpose to wrap error-handle-releasing functions (overloads)
 * to be used in the error handling functions.
 * The handle can be passed as (a reference to) the raw handle or the handle wrapper.
 * In both cases the handle itself should be released and its value "cleared"
 * for possible reuse. */
struct ErrorCleaner
{
  static void release_and_clear(gsc::GsErrorH& h)
  {
    gsc::gsErrorRelease(h, GsIgnoreErrorInfo);
    h = GsInvalidH;
  }

  static void release_and_clear(Error& h) { h.release(); }
};

/* Error handling helper function.
 * No-op if the the passed error handle or handle-wrapper does not carry any error.
 * In the opposite case it "logs" the error message using logger function passed
 * from the user, including optional prefix string with user defined context description. */
template <typename Terrh>
static inline void logOnError(Terrh& hErr,
                              std::function<void(const std::string&)> logFn,
                              const char* optionalMessage = nullptr)
{
  if (hErr == GsInvalidH)
  {
    return;
  }

  const char* errMsg = gsErrorCstr(hErr, GsIgnoreErrorInfo);
  if (errMsg == nullptr) /* (extra safety, unexpected) */
  {
    errMsg = "Failed to obtain error message";
  }
  /* Install the scope exit cleaner to release the error handle when leaving the scope
   * (but not earlier, we need it valid while using/logging its error message. 
   * Note: as an alternative, we could create std::string from it right away and use it as such. */
  ScopeExit errReleaser([&]() { ErrorCleaner::release_and_clear(hErr); });
  if (!logFn)
  {
    return;
  }
  if (optionalMessage == nullptr)
  {
    logFn(errMsg);
  }
  else
  {
    /* Assumes that the caller formats the message in a way assuming that the exception message follows,
     * this can be revised/changed. */
    logFn(std::string(optionalMessage) + std::string(errMsg));
  }
}

/* Error handling helper function.
 * No-op if the the passed error handle or handle-wrapper does not carry any error.
 * In the opposite case it throws an exception carrying the error message,
 * including optional prefix string with user defined context description. */
template <typename Terrh>
static inline void throwOnError(Terrh& hErr, const char* optionalMessage = nullptr)
{
  /* Re-(ab-)using the logOnError() version, we pass the "exeption-throw" as the logging function. */
  logOnError(
    hErr,
    [](const std::string& logStr) { throw std::runtime_error(logStr); },
    optionalMessage);
}

} /* namespace gscx */

#endif /* GENISTREAM_C_HELPERS_HPP_INCLUDED */
