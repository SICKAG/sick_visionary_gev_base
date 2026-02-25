/* Copyright 2025 SICK AG. All rights reserved.
 *
 * Project: GenIStreamC
 * File:    GsDiscoveredCamera.h
 * Brief:   Functions providing information about discovered cameras. */

#ifndef GS_DISCOVERED_CAMERA_H_INCLUDED
#define GS_DISCOVERED_CAMERA_H_INCLUDED

#include "GsApi.h"

#include "GsString.h"
#include "GsError.h"

#if defined(__cplusplus)
namespace gsc
{
#endif

/*! \file
 *! \brief Functions providing information about discovered cameras.
 */

/*! \brief Handle for discovered camera object providing information about each device (see also \ref sec_api_handles).

    \details Represents a camera that has been found via \ref GsDiscoveryH. It is
    designed to not hold any underlying connection related resources open. */
typedef struct GsDiscoveredCameraT* GsDiscoveredCameraH;

/*! \brief Retrieves display name of the camera.

    \details The string is obtained as a C null-terminated string (const char*).
    The retrieved null-terminated string is owned by the instance and is valid as long as 
    the handle remains valid (and is not eventually invalidated by further discovery rounds).

    \param[in] discoveredCamera Discovered camera object handle.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return C null-terminated string (const char*) carrying the display name.
    */
GS_API const char* gsDiscoveredCameraGetDisplayName(GsDiscoveredCameraH discoveredCamera, GsErrorH* pErrorInfo);

/*! \brief Retrieves camera's user defined name - the name set by the in the GenICam parameter DeviceUserID.

    \details The string is obtained as a C null-terminated string (const char*).
    The retrieved null-terminated string is owned by the instance and is valid as long as 
    the handle remains valid (and is not eventually invalidated by further discovery rounds).

    \param[in] discoveredCamera Discovered camera object handle.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return C null-terminated string (const char*) carrying the user defined name name.
    */
GS_API const char* gsDiscoveredCameraGetUserDefinedName(GsDiscoveredCameraH discoveredCamera, GsErrorH* pErrorInfo);

/*! \brief Retrieves unique serial number of the camera.

    \details The string is obtained as a C null-terminated string (const char*).
    The retrieved null-terminated string is owned by the instance and is valid as long as 
    the handle remains valid (and is not eventually invalidated by further discovery rounds).

    \param[in] discoveredCamera Discovered camera object handle.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return C null-terminated string (const char*) carrying the serial number.
    */
GS_API const char* gsDiscoveredCameraGetSerialNumber(GsDiscoveredCameraH discoveredCamera, GsErrorH* pErrorInfo);

/*! \brief Retrieves model name of the camera.

    \details The string is obtained as a C null-terminated string (const char*).
    The retrieved null-terminated string is owned by the instance and is valid as long as 
    the handle remains valid (and is not eventually invalidated by further discovery rounds).

    \param[in] discoveredCamera Discovered camera object handle.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return C null-terminated string (const char*) carrying the model name.
    */
GS_API const char* gsDiscoveredCameraGetModel(GsDiscoveredCameraH discoveredCamera, GsErrorH* pErrorInfo);

/*! \brief Retrieves vendor name of the camera.

    \details The string is obtained as a C null-terminated string (const char*).
    The retrieved null-terminated string is owned by the instance and is valid as long as 
    the handle remains valid (and is not eventually invalidated by further discovery rounds).

    \param[in] discoveredCamera Discovered camera object handle.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return C null-terminated string (const char*) carrying the vendor name.
    */
GS_API const char* gsDiscoveredCameraGetVendor(GsDiscoveredCameraH discoveredCamera, GsErrorH* pErrorInfo);

/*! \brief Retrieves version string of the camera.

    \details The string is obtained as a C null-terminated string (const char*).
    The retrieved null-terminated string is owned by the instance and is valid as long as 
    the handle remains valid (and is not eventually invalidated by further discovery rounds).

    \param[in] discoveredCamera Discovered camera object handle.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return C null-terminated string (const char*) carrying the camera version.
    */
GS_API const char* gsDiscoveredCameraGetVersion(GsDiscoveredCameraH discoveredCamera, GsErrorH* pErrorInfo);

/*! \brief Retrieves current IP address of the camera.

    \details The address is returned as an integer in host byte order.

    \param[in] discoveredCamera Discovered camera object handle.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return The current IP address as an integer.
    */
GS_API uint32_t gsDiscoveredCameraGetIpAddress(GsDiscoveredCameraH discoveredCamera, GsErrorH* pErrorInfo);

/*! \brief Retrieves current subnet mask of the camera.

    \details The mask is returned as an integer in host byte order.

    \param[in] discoveredCamera Discovered camera object handle.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return The current subnet mask as an integer.
    */
GS_API uint32_t gsDiscoveredCameraGetSubnetMask(GsDiscoveredCameraH discoveredCamera, GsErrorH* pErrorInfo);

/*! \brief Retrieves the MAC address of the camera.

    \details The address is returned as an integer in host byte order.

    \param[in] discoveredCamera Discovered camera object handle.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return The MAC address as an integer.
    */
GS_API uint64_t gsDiscoveredCameraGetMacAddress(GsDiscoveredCameraH discoveredCamera, GsErrorH* pErrorInfo);

/** \brief Accessibility states of the camera (see \ref gsDiscoveredCameraGetAccessStatus). */
enum GsAccessStatusE
{
  /** The camera accessibility is not known. */
  egsAccessStatusUnknown = 0,
  /** The camera is available for read/write access. */
  egsAccessStatusReadWrite = 1,
  /** The camera is available for read only access. */
  egsAccessStatusReadOnly = 2,
  /** The camera is not accessible. */
  egsAccessStatusNoAccess = 3,
  /** The camera has already been opened by another process/host. */
  egsAccessStatusBusy = 4,
  /** The camera has already been opened by this process. */
  egsAccessStatusOpenReadWrite = 5,
  /** The camera has already been opened by this process. */
  egsAccessStatusOpenRead = 6
};

/*! \brief Retrieves the camera's access status at the time of discovery.

    \details The access status describes whether the camera can be connected to, is busy etc.
    The possible values are listed in the corresponding enumeration.

    \param[in] discoveredCamera Discovered camera object handle.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return The access status at the time of discovery.
    */
GS_API int32_t gsDiscoveredCameraGetAccessStatus(GsDiscoveredCameraH discoveredCamera, GsErrorH* pErrorInfo);

/*! \brief Releases the discovered camera handle obtained from a previous API call.

    \details After this point, the handle is invalid and cannot be used in any subsequent API call.
    Using it is considered undefined behavior (and can lead to crash).
    See also \ref sec_api_handles.
    Same as with most handle-release calls, the return value and extended error info is provided
    for info purposes, although the application cannot do much with the problem if such function fails
    during the cleanup, except perhaps for logging such problem. See also \ref sec_error_handling.

    \param[in] discoveredCamera Handle to be released.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Success of the operation (see also \ref sec_error_handling).
    */
GS_API GsRet gsDiscoveredCameraRelease(GsDiscoveredCameraH discoveredCamera, GsErrorH* pErrorInfo);

#ifdef __cplusplus
} /* end of namespace gsc */
#endif

#endif /* GS_DISCOVERED_CAMERA_H_INCLUDED */
