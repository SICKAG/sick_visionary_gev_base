/* Copyright 2025 SICK AG. All rights reserved.
 *
 * Project: GenIStreamC
 * File:    GsFrameGrabber.h
 * Brief:   Functions for frame grabber functionality (acquiring frames from a camera). */

#ifndef GS_FRAME_GRABBER_H_INCLUDED
#define GS_FRAME_GRABBER_H_INCLUDED

#include "GsApi.h"

#include "GsGrabResult.h"
#include "GsError.h"

#if defined(__cplusplus)
namespace gsc
{
#endif

/*! \file
 *! \brief Functions for frame grabber functionality (acquiring frames from a camera).
 */

/*! \brief Handle for a frame grabber object allowing grabbing frames from a camera (see also \ref sec_api_handles).

    \details Takes care of memory allocation and starting of both the GenTL
    acquisition engine and telling the camera to start acquisition.

    This object depends on its parent \ref GsCameraH object, i.e., to use
    this object you must ensure the \ref GsCameraH object is connected and not released. */
typedef struct GsFrameGrabberT* GsFrameGrabberH;

/*! \brief Starts acquisition on both camera and receiver.

    \details The operation can fail for example if the camera is disconnected,
    if this grabber has already been started, if the camera did not allow starting acquisition or if the
    configuration of the camera has changed so that the payload size is different than when this grabber 
    was created.

    If you changed any configuration parameter on the camera after creating the frame grabber, you should
    create a new instance before starting acquisition.

    \param[in] frameGrabber Frame grabber object handle.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Success of the operation (see also \ref sec_error_handling).
    */
GS_API GsRet gsFrameGrabberStart(GsFrameGrabberH frameGrabber, GsErrorH* pErrorInfo);

/*! \brief Stops acquisition on both the camera and receiver.

    \param[in] frameGrabber Frame grabber object handle.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Success of the operation (see also \ref sec_error_handling).
    */
GS_API GsRet gsFrameGrabberStop(GsFrameGrabberH frameGrabber, GsErrorH* pErrorInfo);

/*! \brief Get the next \ref GsFrameH available in a \ref GsGrabResultH.

    \details If no frame is available, the function blocks indefinitely until one is
    available, the grabber is stopped or the camera is disconnected. If the
    camera is disconnected, the function returns an aborted grab result.
   
    If frames have been lost, the function returns a result indicating what
    frames are missing and the actually found frame will be returned in the
    next call. If the frame is incomplete, i.e., some part of the data was not
    successfully received from the camera, the returned result will contain a
    frame but indicate that the frame is incomplete.

    The \ref GsGrabResultH handle created by a <em>successful</em> call to this function
    must be properly released using \ref gsGrabResultRelease when not used any more.
    See also \ref sec_api_handles.

    \param[in] frameGrabber Frame grabber object handle.
    \param[out] pGrabResult Pointer to receive handle to the grab result object.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Success of the operation (see also \ref sec_error_handling).
   */
GS_API GsRet gsFrameGrabberGrabNext(GsFrameGrabberH frameGrabber, GsGrabResultH* pGrabResult, GsErrorH* pErrorInfo);

/*! \brief Releases the frame grabber handle obtained from a previous API call.

    \details After this point, the handle is invalid and cannot be used in any subsequent API call.
    Using it is considered undefined behavior (and can lead to crash).
    See also \ref sec_api_handles.
    Same as with most handle-release calls, the return value and extended error info is provided
    for info purposes, although the application cannot do much with the problem if such function fails
    during the cleanup, except perhaps for logging such problem. See also \ref sec_error_handling.

    \param[in] frameGrabber Handle to be released.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Success of the operation (see also \ref sec_error_handling).
    */
GS_API GsRet gsFrameGrabberRelease(GsFrameGrabberH frameGrabber, GsErrorH* pErrorInfo);

#ifdef __cplusplus
} /* end of namespace gsc */
#endif

#endif /* GS_FRAME_GRABBER_H_INCLUDED */
