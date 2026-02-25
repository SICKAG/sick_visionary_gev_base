/* Copyright 2025 SICK AG. All rights reserved.
 *
 * Project: GenIStreamC
 * File:    GsCamera.h
 * Brief:   Functions providing control over a connected camera. */

#ifndef GS_CAMERA_H_INCLUDED
#define GS_CAMERA_H_INCLUDED

#include "GsApi.h"

#include "GsParameters.h"
#include "GsFrameGrabber.h"
#include "GsStatistics.h"
#include "GsCameraFile.h"
#include "GsString.h"
#include "GsError.h"

#if defined(__cplusplus)
namespace gsc
{
#endif

/*! \file
 *! \brief Functions providing control over a connected camera/device.
 */

/*! \brief Handle for a camera object controlling a connected camera/device object (see also \ref sec_api_handles).

    \details Allows access to configuration parameters. It also allows you to create a frame grabber object
    (\ref GsFrameGrabberH) to grab frames. */
typedef struct GsCameraT* GsCameraH;

/*! \brief Creates a handle to the parameters object allowing to read and write parameters of the camera.

    \details Note that the parameters access depends on the camera itself, i.e. to access the parameters
    you must ensure the parent (camera) object is connected and not released.
    The \ref GsParametersH handle created by a <em>successful</em> call to this function
    must be properly released using \ref gsParametersRelease when not used any more.
    See also \ref sec_api_handles.

    \param[in] camera Camera object handle.
    \param[out] pParameters Pointer to receive handle to the camera parameters object.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Success of the operation (see also \ref sec_error_handling).
   */
GS_API GsRet gsCameraCreateParameters(GsCameraH camera, GsParametersH* pParameters, GsErrorH* pErrorInfo);

/*! \brief Creates a handle to the frame grabber for this camera and allocates buffers that will
   * be used to store received frames.

    \details Note that the frame grabber functionality depends on the camera itself, i.e. to grab frames
    you must ensure the parent (camera) object is connected and not released.

    The size of the buffers will depend on the configured payload size, i.e.,
    the settings of the camera. If you reconfigure the camera you need to
    create a new \ref GsFrameGrabberH.
   
    The number of buffers you should choose depends on your application but is
    a trade-off between the amount of memory used and the risk of losing data
    because buffers are not readily available.

    The \ref GsFrameGrabberH handle created by a <em>successful</em> call to this function
    must be properly released using \ref gsFrameGrabberRelease when not used any more.
    See also \ref sec_api_handles.

    \param[in] camera Camera object handle.
    \param[in] buffersCount The number of buffers to allocate.
    \param[out] pFrameGrabber Pointer to receive handle to the frame grabber object.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Success of the operation (see also \ref sec_error_handling).
   */
GS_API GsRet gsCameraCreateFrameGrabber(GsCameraH camera,
                                        size_t buffersCount,
                                        GsFrameGrabberH* pFrameGrabber,
                                        GsErrorH* pErrorInfo);

/*! \brief Retrieves a snapshot of GigE Vision packet and block statistics from
    currently connected camera data stream.

    \details The statistics is retrieved from underlying GenTL producer and always reflects
    current state of the individual counters at the point the function was called.

    The \ref GsStatisticsH handle created by a <em>successful</em> call to this function
    must be properly released using \ref gsStatisticsRelease when not used any more.
    See also \ref sec_api_handles.

    \param[in] camera Camera object handle.
    \param[out] pStatistics Pointer to receive handle to the data stream statistics object.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Success of the operation (see also \ref sec_error_handling).
   */
GS_API GsRet gsCameraGetDataStreamStatistics(GsCameraH camera, GsStatisticsH* pStatistics, GsErrorH* pErrorInfo);

/*! \brief Checks if the file is implemented on the camera, i.e., if it supports such a file.

    \details GsFalse for non-existing file. If the file is implemented does not mean it is actually
    available (readable/writable) at every moment.

    To get access to the file, use \ref gsCameraGetFile.

    \param[in] camera Camera object handle.
    \param[in] pFileName Name of the file to access.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Query result as a \ref GsBool value.
    */
GS_API GsBool gsCameraIsImplementedFile(GsCameraH camera, const char* pFileName, GsErrorH* pErrorInfo);

/*! \brief Creates a handle to the camera file object allowing to access a file on the camera.

    \details Allows to access (query, read, ...) camera files through the standard GenICam file access
    protocol. The names and purpose of individual supported files can be found in documentation
    of each respective camera model.

    \details Note that the file access depends on the camera itself, i.e. to access the file
    you must ensure the parent (camera) object is connected and not released.
    The \ref GsCameraFileH handle created by a <em>successful</em> call to this function
    must be properly released using \ref gsCameraFileRelease when not used any more.
    See also \ref sec_api_handles.

    \param[in] camera Camera object handle.
    \param[in] pFileName Name of the file to access.
    \param[out] pFile Pointer to receive handle to the camera file object.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Success of the operation (see also \ref sec_error_handling).
   */
GS_API GsRet gsCameraGetFile(GsCameraH camera, const char* pFileName, GsCameraFileH* pFile, GsErrorH* pErrorInfo);

/*! \brief Releases the camera handle obtained from a previous API call.

    \details After this point, the handle is invalid and cannot be used in any subsequent API call.
    Using it is considered undefined behavior (and can lead to crash).
    See also \ref sec_api_handles.
    Same as with most handle-release calls, the return value and extended error info is provided
    for info purposes, although the application cannot do much with the problem if such function fails
    during the cleanup, except perhaps for logging such problem. See also \ref sec_error_handling.

    \param[in] camera Handle to be released.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Success of the operation (see also \ref sec_error_handling).
    */
GS_API GsRet gsCameraRelease(GsCameraH camera, GsErrorH* pErrorInfo);

#ifdef __cplusplus
} /* end of namespace gsc */
#endif

#endif /* GS_CAMERA_H_INCLUDED */
