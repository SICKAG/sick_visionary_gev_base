/* Copyright 2025 SICK AG. All rights reserved.
 *
 * Project: GenIStreamC
 * File:    GsUtilities.h
 * Brief:   Utility functions not related to a particular object/handle type. */

#ifndef GS_UTILITIES_H_INCLUDED
#define GS_UTILITIES_H_INCLUDED

#include "GsApi.h"

#include "GsError.h"
#include "GsString.h"

#if defined(__cplusplus)
namespace gsc
{
#endif

/*! \file
 *! \brief Utility functions not related to a particular object/handle type.
 */

/*! \brief Converts IP address from numeric to string representation.

    \details The string is obtained as a handle to newly created GsString object.
    The \ref GsStringH handle created by a <em>successful</em> call to this function
    must be properly released using \ref gsStringRelease when not used any more.
    See also \ref sec_api_handles.

    \param[in] ipAddressNum IP address as an integer in host byte order.
    \param[out] pIpAddressStr Pointer to receive handle to string object carrying the conversion result.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Success of the operation (see also \ref sec_error_handling).
    */
GS_API GsRet gsIpAddressToString(uint32_t ipAddressNum, GsStringH* pIpAddressStr, GsErrorH* pErrorInfo);

/*! \brief Converts IP address from string to numeric representation.

    \param[in] pIpAddressStr IP address in string format.
    \param[out] pIpAddressNum Pointer to receive converted IP address as an integer in host byte order.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Success of the operation (see also \ref sec_error_handling).
    */
GS_API GsRet gsIpAddressFromString(const char* pIpAddressStr, uint32_t* pIpAddressNum, GsErrorH* pErrorInfo);

#ifdef __cplusplus
} /* namespace gsc */
#endif

#endif /* GS_UTILITIES_H_INCLUDED */
