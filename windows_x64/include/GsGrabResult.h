/* Copyright 2025 SICK AG. All rights reserved.
 *
 * Project: GenIStreamC
 * File:    GsGrabResult.h
 * Brief:   Functions for grab result functionality (querying results of a frame grab operation). */

#ifndef GS_GRAB_RESULT_H_INCLUDED
#define GS_GRAB_RESULT_H_INCLUDED

#include "GsApi.h"

#include "GsFrame.h"
#include "GsError.h"

#if defined(__cplusplus)
namespace gsc
{
#endif

/*! \file
 *! \brief Functions for grab result functionality (querying results of a frame grab operation).
 */

/*! \brief Handle for a grab result object allowing query information about result of a grab operation (see also \ref sec_api_handles).

    \details Object carrying results when grabbing frames using the \ref GsFrameGrabberH
    object. Container that contains and can provide \ref GsFrameH instances if the grab was successful.
   
    If the grab operation timed out, the result will be indicated as such. If the
    grabber was stopped, the result will be indicated as aborted.
   
    When frames have been lost for some reason, the result will indicate it and not contain a frame. 
    Entire frames can be lost if there is so much packet loss on the transport layer
    that the frame cannot be reconstructed even after requesting resends from the
    camera, or if too few buffers have been allocated in the grabber. Frame loss
    is detected when frame IDs are not consecutive, i.e., the found frame is
    immediately available and is returned in the next grab call.
   
    The result also makes a distinction between incomplete and complete frames.
    Incomplete frame means that some part of the data was not received, i.e., the
    image or metadata is corrupt. See corresponding queries in frame object interface. */
typedef struct GsGrabResultT* GsGrabResultH;

/*! \brief Queries if the result indicates that some frames have been lost.
    \param[in] grabResult Grab result object handle.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Query result as a \ref GsBool value.
   */
GS_API GsBool gsGrabResultHasLostFrames(GsGrabResultH grabResult, GsErrorH* pErrorInfo);

/*! \brief Queries if the result contains a frame, complete or incomplete.

    \param[in] grabResult Grab result object handle.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Query result as a \ref GsBool value.
   */
GS_API GsBool gsGrabResultHasFrame(GsGrabResultH grabResult, GsErrorH* pErrorInfo);

/*! \brief Creates handle to the frame object if the result contains a frame and considered OK.

    \details The \ref GsFrameH handle created by a <em>successful</em> call to this function
    must be properly released using \ref gsFrameRelease when not used any more.
    See also \ref sec_api_handles.

    \param[in] grabResult Grab result object handle.
    \param[in] failIfIncomplete Controls whether an incomplete frame is considered OK (accepted).
    \param[out] pFrame Pointer to receive handle to the frame object.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Success of the operation (see also \ref sec_error_handling).
   */
GS_API GsRet gsGrabResultGetFrame(GsGrabResultH grabResult,
                                  GsBool failIfIncomplete,
                                  GsFrameH* pFrame,
                                  GsErrorH* pErrorInfo);

/*! \brief Queries the number of frames in the range of detected lost frames.

    \param[in] grabResult Grab result object handle.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Number of lost frames.
   */
GS_API size_t gsGrabResultGetLostFrameCount(GsGrabResultH grabResult, GsErrorH* pErrorInfo);

/*! \brief Releases the grab result handle obtained from a previous API call.

    \details After this point, the handle is invalid and cannot be used in any subsequent API call.
    Using it is considered undefined behavior (and can lead to crash).
    See also \ref sec_api_handles.
    Same as with most handle-release calls, the return value and extended error info is provided
    for info purposes, although the application cannot do much with the problem if such function fails
    during the cleanup, except perhaps for logging such problem. See also \ref sec_error_handling.

    \param[in] grabResult Handle to be released.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Success of the operation (see also \ref sec_error_handling).
    */
GS_API GsRet gsGrabResultRelease(GsGrabResultH grabResult, GsErrorH* pErrorInfo);

#ifdef __cplusplus
} /* end of namespace gsc */
#endif

#endif /* GS_GRAB_RESULT_H_INCLUDED */
