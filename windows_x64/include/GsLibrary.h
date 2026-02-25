/* Copyright 2025 SICK AG. All rights reserved.
 *
 * Project: GenIStreamC
 * File:    GsLibrary.h
 * Brief:   Functions providing the top/library level functionality. */

#ifndef GS_LIBRARY_H_INCLUDED
#define GS_LIBRARY_H_INCLUDED

#include "GsApi.h"

#include "GsDiscovery.h"
#include "GsError.h"

#if defined(__cplusplus)
namespace gsc
{
#endif

/*! \file
 *! \brief Functions providing the top/library level functionality.
 */

/*! \brief Initializes the library.

    \details This function must be called before any other use of the library.
    Other calls will fail if the library is not properly initialized.

    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Success of the operation (see also \ref sec_error_handling).
   */
GS_API GsRet gsLibraryInit(GsErrorH* pErrorInfo);

/*! \brief Closes the library.

    \details This function must be called as a last call to the library to perform final cleanup
    wen the library is no more used.

    Note that it is still required to properly release any active handles before closing the library,
    otherwise their associated resources will remain dangling.

    Same as with other cleanup calls (such as handle-release calls), the return value and extended error 
    info is provided for info purposes, although the application cannot do much with the problem if such 
    function fails during the cleanup, except perhaps for logging such problem. See also \ref sec_error_handling.

    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Success of the operation (see also \ref sec_error_handling).
   */
GS_API GsRet gsLibraryClose(GsErrorH* pErrorInfo);

/*! \brief Gets handle to the device discovery object, if the library is initialized.

    \details Note that a single internal discovery object is created when initializing the library and 
    remains in use throughout the library lifetime. Getting multiple discovery handles, they all internally 
    share the same functionality, their use will be serialized and not independent each on the other.
    Prefer using single discovery handle.

    The \ref GsDiscoveryH handle created by a <em>successful</em> call to this function
    must be properly released using \ref gsDiscoveryRelease when not used any more.
    See also \ref sec_api_handles.

    The library must be initialized prior to this call.

    \param[out] pDiscovery Pointer to receive handle to the discovery object.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Success of the operation (see also \ref sec_error_handling).
   */
GS_API GsRet gsLibraryGetDiscovery(GsDiscoveryH* pDiscovery, GsErrorH* pErrorInfo);

#ifdef __cplusplus
} /* namespace gsc */
#endif

#endif /* GS_LIBRARY_H_INCLUDED */
