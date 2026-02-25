/* Copyright 2025 SICK AG. All rights reserved.
 *
 * Project: GenIStreamC
 * File:    GsStringList.h
 * Brief:   Functions supporting exchange of string arrays/lists through the C API. */

#ifndef GS_STRING_LIST_H_INCLUDED
#define GS_STRING_LIST_H_INCLUDED

#include "GsApi.h"

#include "GsError.h"

#if defined(__cplusplus)
namespace gsc
{
#endif

/*! \file
 *! \brief Functions supporting exchange of string arrays/lists through the C API.
 */

/*! \brief Handle for string list objects (see also \ref sec_api_handles). */
typedef struct GsStringListT* GsStringListH;

/*! \brief Queries number of strings in the list.

    \param[in] strList String list object handle.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Number of the strings in the list.
   */
GS_API size_t gsStringListGetSize(GsStringListH strList, GsErrorH* pErrorInfo);

/*! \brief Retrieves a string carried by the string list object.

    \details The index selects the entry to return from the list.

    The size of the list can be queried using \ref gsStringListGetSize.

    \details The string is obtained as a C null-terminated string (const char*).
    The retrieved null-terminated string is owned by the instance and is valid as long as 
    the string list handle remains valid (and is not eventually modified using any string-list modification functions).

    \param[in] strList Handle to the string list being queried.
    \param[in] index Index (zero based) to the list of strings.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return C null-terminated string (const char*) carried by the string list object.
    */
GS_API const char* gsStringListGetCstr(GsStringListH strList, size_t index, GsErrorH* pErrorInfo);

/*! \brief Releases the string list handle obtained from a previous API call.

    \details After this point, the handle is invalid and cannot be used in any subsequent API call.
    Using it is considered undefined behavior (and can lead to crash).
    See also \ref sec_api_handles.
    Same as with most handle-release calls, the return value and extended error info is provided
    for info purposes, although the application cannot do much with the problem if such function fails
    during the cleanup, except perhaps for logging such problem. See also \ref sec_error_handling.

    \param[in] strList Handle to be released.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Success of the operation (see also \ref sec_error_handling).
    */
GS_API GsRet gsStringListRelease(GsStringListH strList, GsErrorH* pErrorInfo);

#ifdef __cplusplus
} /* namespace gsc */
#endif

#endif /* GS_STRING_LIST_H_INCLUDED */
