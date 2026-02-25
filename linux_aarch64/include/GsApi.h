/* Copyright 2025 SICK AG. All rights reserved.
 *
 * Project: GenIStreamC
 * File:    GsApi.h
 * Brief:   Common tools shared by individual GenIStream API headers. */

#ifndef GS_API_H_INCLUDED
#define GS_API_H_INCLUDED

#include <stdint.h>
#include <stddef.h>

/*! \file
 *! \brief Common tools shared by individual GenIStream API headers.
 */

/*! \brief Type representing return value of GenIStreamC API functions.

    \details Zero value means the call was successful - and no extended error information
    would be generated. Nonzero value means the call failed and the API will generate
    extended error info, if the user asked for it. See \ref sec_error_handling.
    Nevertheless, we recommend to use the \ref GsOK macro to interpret whether the return
    value is a success, it will make the user code independent on detailed interpretation
    of the return value or possible variations in future versions of the library.
    No further details about the possible failure (non-zero) return values are documented,
    extended error information should be requested if required.
    */
typedef int32_t GsRet;

/*! \brief Checks if a function return value (\ref GsRet) represents a success.

    \details This macro helps to explicitly interpret the API functions' return value,
    \ref GsRet, as a Boolean, no matter if the API is used from C or C++ context.
    True means the call was successful (no error occurred and no extended error info
    will be generated).

    \param[in] ret The return value of any GenIStreamC API function.
    \return Boolean-like representation of whether the return value is a success.
   */
#define GsOK(ret) (ret == 0)

/*! \brief Invalid value for all GenIStreamC API handle types.

    \details Can be used for example to initialize handles before use.
    */
#define GsInvalidH NULL

/*! \brief Value indicating that no extended error info is required from given API call.

    \details Can be passed for clarity/readability in place of the extended error info handle,
    the optional last parameter of individual API calls.
    */
#define GsIgnoreErrorInfo NULL

/*! \brief Type representing a Boolean value in GenIStreamC API.

    \details Zero value means \ref GsFalse, value of one means \ref GsTrue.
    An own Boolean type is introduced to ensure the API (and also ABI)
    of the library is useable and stable across all C and C++ compilers.
    */
typedef int32_t GsBool;

/*! \brief Value representing "false" in \ref GsBool data type.
    */
#define GsFalse GsBool(0)

/*! \brief Value representing "true" in \ref GsBool data type.
    */
#define GsTrue GsBool(1)

/*! \brief Checks if a \ref GsBool value represents "false".

    \details This macro helps to explicitly interpret the \ref GsBool value
    as a native Boolean, no matter if the API is used from C or C++ context.

    \param[in] val The \ref GsBool value to be inspected.
    \return Boolean-like representation of whether the value is a Boolean false.
   */
#define GsIsFalse(val) (val == GsFalse)

/*! \brief Checks if a \ref GsBool value represents "tre".

    \details This macro helps to explicitly interpret the \ref GsBool value
    as a native Boolean, no matter if the API is used from C or C++ context.

    \param[in] val The \ref GsBool value to be inspected.
    \return Boolean-like representation of whether the value is a Boolean true.
   */
#define GsIsTrue(val) (!GsIsFalse(val))

/*! \cond UNDOCUMENTED_API_DETAILS */
/* Note: the API exporting details don't need specific documentation. */

/* System specific infrastructure to export individual C API calls */
#if defined(_WIN32)
#if defined(GS_DLL_EXPORTS)
#define GS_EXPORT __declspec(dllexport)
#else
#define GS_EXPORT __declspec(dllimport)
#endif
#else
#define GS_EXPORT __attribute__((visibility("default")))
#endif

#if defined(__cplusplus)
#define GS_EXTERNC extern "C"
#else
#define GS_EXTERNC
#endif

#define GS_API GS_EXTERNC GS_EXPORT

/*! \endcond (UNDOCUMENTED_API_DETAILS) */

#endif /* GS_API_H_INCLUDED */
