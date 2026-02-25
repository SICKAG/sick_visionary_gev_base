/* Copyright 2025 SICK AG. All rights reserved.
 *
 * Project: GenIStreamC
 * File:    GsString.h
 * Brief:   Functions supporting exchange of text/string information through the C API. */

#ifndef GS_STRING_H_INCLUDED
#define GS_STRING_H_INCLUDED

#include "GsApi.h"

#include "GsError.h"

#if defined(__cplusplus)
namespace gsc
{
#endif

/*! \file
 *! \brief Functions supporting exchange of text/string information through the C API.
 */

/*! \brief Handle for string objects (see also \ref sec_api_handles). */
typedef struct GsStringT* GsStringH;

/*! \brief Retrieves string description of the error.

    \details The string is obtained as a handle to newly created GsString object.
    The \ref GsStringH handle created by a <em>successful</em> call to this function
    must be properly released using \ref gsStringRelease when not used any more.
    See also \ref sec_api_handles.

    \param[in] error Handle to the error being queried.
    \param[out] pString Pointer to receive handle to string object describing the error.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Success of the operation (see also \ref sec_error_handling).
    */
GS_API GsRet gsErrorString(GsErrorH error, GsStringH* pString, GsErrorH* pErrorInfo);
/* Note: gsErrorString declared here to avoid problems with circular dependency
 * between GsString.h and GsError.h headers. */

/*! \brief Retrieves the actual string carried by the string object.

    \details The string is obtained as a C null-terminated string (const char*).
    The retrieved null-terminated string is owned by the instance and is valid as long as 
    the string handle remains valid (and is not eventually modified using any string modification functions).

    \param[in] str Handle to the string being queried.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return C null-terminated string (const char*) carried by the string object.
    */
GS_API const char* gsStringCstr(GsStringH str, GsErrorH* pErrorInfo);

/*! \brief Releases the string handle obtained from a previous API call.

    \details After this point, the handle is invalid and cannot be used in any subsequent API call.
    Using it is considered undefined behavior (and can lead to crash).
    See also \ref sec_api_handles.
    Same as with most handle-release calls, the return value and extended error info is provided
    for info purposes, although the application cannot do much with the problem if such function fails
    during the cleanup, except perhaps for logging such problem. See also \ref sec_error_handling.

    \param[in] str Handle to be released.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Success of the operation (see also \ref sec_error_handling).
    */
GS_API GsRet gsStringRelease(GsStringH str, GsErrorH* pErrorInfo);

#ifdef __cplusplus
} /* namespace gsc */
#endif

#endif /* GS_STRING_H_INCLUDED */
