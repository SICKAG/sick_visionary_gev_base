/* Copyright 2025 SICK AG. All rights reserved.
 *
 * Project: GenIStreamC
 * File:    GsDiscovery.h
 * Brief:   Functions providing device discovery related services. */

#ifndef GS_DISCOVERY_H_INCLUDED
#define GS_DISCOVERY_H_INCLUDED

#include "GsApi.h"

#include "GsDiscoveredCamera.h"
#include "GsCamera.h"
#include "GsError.h"

#if defined(__cplusplus)
namespace gsc
{
#endif

/*! \file
 *! \brief Functions providing device discovery related services.
 */

/*! \brief Handle for discovery object responsible to discover devices and connect to them (see also \ref sec_api_handles). */
typedef struct GsDiscoveryT* GsDiscoveryH;

/*! \brief Scans all network interfaces and stores information on found cameras.

    \details The information about number and details of discovered cameras is available after this call
    through corresponding discovery functions.
    Beware that if you obtain multiple discovery handles, they all internally share the same functionality,
    their use will be serialized and not independent each on the other. Prefer using single discovery handle.

    \param[in] discovery Discovery object handle.
    \param[in] timeoutMs Timeout (in milliseconds) to wait for responses per network interface to scan.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Success of the operation (see also \ref sec_error_handling).
   */
GS_API GsRet gsDiscoveryScanForCameras(GsDiscoveryH discovery, uint32_t timeoutMs, GsErrorH* pErrorInfo);

/*! \brief Queries number of cameras (devices) discovered during the last discovery round.

    \details The result is invalidated by every new call to \ref gsDiscoveryScanForCameras.

    \param[in] discovery Discovery object handle.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Number of the discovered cameras.
   */
GS_API size_t gsDiscoveryGetNumDiscoveredCameras(GsDiscoveryH discovery, GsErrorH* pErrorInfo);

/*! \brief Creates handle to the discovered camera object discovered during the last discovery round.

    \details The result is invalidated by every new call to \ref gsDiscoveryScanForCameras.

    The index selects the entry to return from the internal array of discovered cameras.

    The size of the array can be queried using \ref gsDiscoveryGetNumDiscoveredCameras.

    The \ref GsDiscoveredCameraH handle created by a <em>successful</em> call to this function
    must be properly released using \ref gsDiscoveredCameraRelease when not used any more.
    See also \ref sec_api_handles.

    \param[in] discovery Discovery object handle.
    \param[in] index Index (zero based) to the array of discovered cameras.
    \param[out] pDiscoveredCamera Pointer to receive handle to the discovered camera object.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Success of the operation (see also \ref sec_error_handling).
   */
GS_API GsRet gsDiscoveryGetDiscoveredCamera(GsDiscoveryH discovery,
                                            size_t index,
                                            GsDiscoveredCameraH* pDiscoveredCamera,
                                            GsErrorH* pErrorInfo);

/*! \brief Connects to and creates handle to the camera object discovered during the last discovery round.

    \details Connects to a camera given an information object, e.g., received from \ref
    gsDiscoveryGetDiscoveredCamera. The connection is closed when releasing the handle.
    The \ref GsCameraH handle created by a <em>successful</em> call to this function
    must be properly released using \ref gsCameraRelease when not used any more.
    See also \ref sec_api_handles.

    \param[in] discovery Discovery object handle.
    \param[in] discoveredCamera Handle to the discovered camera object received from previous scan.
    \param[out] pCamera Pointer to receive handle to the connected camera object.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Success of the operation (see also \ref sec_error_handling).
   */
GS_API GsRet gsDiscoveryConnectToCamera(GsDiscoveryH discovery,
                                        GsDiscoveredCameraH discoveredCamera,
                                        GsCameraH* pCamera,
                                        GsErrorH* pErrorInfo);

/*! \brief Propose a suitable IP address and subnet mask for the device to match the interface configuration.

    \details Intended to be used together with \ref gsDiscoveryForceIp on cameras wich are discovered inaccessible
    (\ref egsAccessStatusNoAccess) due to misconfigured IP address.

    Both values are returned as integers in host byte order.

    The timeout is used internally in situations where the library needs to rescan its internal device list
    to complete the operation. We recommend to use the same timeout value you would use with
    \ref gsDiscoveryScanForCameras.

    \param[in] discovery Discovery object handle.
    \param[in] discoveredCamera Handle to the discovered camera object received from previous scan.
    \param[in] timeoutMs Timeout (in milliseconds) to re-scan the internal device list, if required.
    \param[out] pIpAddress Pointer to receive the proposed IP address as an integer.
    \param[out] pSubnetMask Pointer to receive the proposed subnet mask as an integer.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Success of the operation (see also \ref sec_error_handling).
   */
GS_API GsRet gsDiscoveryProposeIp(GsDiscoveryH discovery,
                                  GsDiscoveredCameraH discoveredCamera,
                                  uint32_t timeoutMs,
                                  uint32_t* pIpAddress,
                                  uint32_t* pSubnetMask,
                                  GsErrorH* pErrorInfo);

/*! \brief Temporarily sets the IP address of a camera.

    \details This can be used to move an unreachable camera to another subnet, so that
    connection is possible.
   
    In general, this is only a temporary change of IP address. In order to make
    the new IP address persistent, one also has to configure corresponding persistent camera
    parameters (such as GevPersistentIPAddress).

    Both values, the IP address and subnet mask, are returned as integers in host byte order.

    The timeout is used internally in situations where the library needs to rescan its internal device list
    to complete the operation. We recommend to use the same timeout value you would use with
    \ref gsDiscoveryScanForCameras.
   
    \note After using this method, one must re-scan with \ref gsDiscoveryScanForCameras
    to find the camera on the new IP address.

    \param[in] discovery Discovery object handle.
    \param[in] discoveredCamera Handle to the discovered camera object received from previous scan.
    \param[in] newIpAddress The new IP address to set, as an integer.
    \param[in] newSubnetMask The new subnet mask to set, as an integer.
    \param[in] timeoutMs Timeout (in milliseconds) to re-scan the internal device list, if required.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Success of the operation (see also \ref sec_error_handling).
   */
GS_API GsRet gsDiscoveryForceIp(GsDiscoveryH discovery,
                                GsDiscoveredCameraH discoveredCamera,
                                uint32_t newIpAddress,
                                uint32_t newSubnetMask,
                                uint32_t timeoutMs,
                                GsErrorH* pErrorInfo);

/*! \brief Releases the discovery handle obtained from a previous API call.

    \details After this point, the handle is invalid and cannot be used in any subsequent API call.
    Using it is considered undefined behavior (and can lead to crash).
    See also \ref sec_api_handles.
    Same as with most handle-release calls, the return value and extended error info is provided
    for info purposes, although the application cannot do much with the problem if such function fails
    during the cleanup, except perhaps for logging such problem. See also \ref sec_error_handling.

    \param[in] discovery Handle to be released.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Success of the operation (see also \ref sec_error_handling).
    */
GS_API GsRet gsDiscoveryRelease(GsDiscoveryH discovery, GsErrorH* pErrorInfo);

#ifdef __cplusplus
} /* end of namespace gsc */
#endif

#endif /* GS_DISCOVERY_H_INCLUDED */
