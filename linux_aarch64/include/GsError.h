/* Copyright 2025 SICK AG. All rights reserved.
 *
 * Project: GenIStreamC
 * File:    GsError.h
 * Brief:   Functions related to extended error reporting. */

#ifndef GS_ERROR_H_INCLUDED
#define GS_ERROR_H_INCLUDED

#include "GsApi.h"

#if defined(__cplusplus)
namespace gsc
{
#endif

/*! \file
 *! \brief Functions related to extended error reporting.
 */

/*! \brief Handle for error objects carrying extended error info (see also \ref sec_api_handles). */
typedef struct GsErrorT* GsErrorH;

/*! \brief Retrieves string description of the error.

    \details The string is obtained as a C null-terminated string (char*).
    The string is owned by the instance and is valid as long as the error handle remains valid.

    \param[in] error Handle to the error being queried.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return C null-terminated string (const char*) describing the error.
    */
GS_API const char* gsErrorCstr(GsErrorH error, GsErrorH* pErrorInfo);
/* Note: gsErrorString() is declared in GsString.h to avoid problems with circular dependency
 * between GsString.h and GsError.h */

/*! \brief Releases the error handle obtained from a previous API call.

    \details After this point, the handle is invalid and cannot be used in any subsequent API call.
    Using it is considered undefined behavior (and can lead to crash).
    See also \ref sec_api_handles.
    Same as with most handle-release calls, the return value and extended error info is provided
    for info purposes, although the application cannot do much with the problem if such function fails
    during the cleanup, except perhaps for logging such problem. See also \ref sec_error_handling.

    \param[in] error Handle to be released.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Success of the operation (see also \ref sec_error_handling).
    */
GS_API GsRet gsErrorRelease(GsErrorH error, GsErrorH* pErrorInfo);

#ifdef __cplusplus
} /* namespace gsc */
#endif

#endif /* GS_ERROR_H_INCLUDED */
