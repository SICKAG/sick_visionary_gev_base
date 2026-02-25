/* Copyright 2025 SICK AG. All rights reserved.
 *
 * Project: GenIStreamC
 * File:    GsFrame.h
 * Brief:   Functions for accessing an acquired frame (abstraction of a GenTL buffer). */

#ifndef GS_FRAME_H_INCLUDED
#define GS_FRAME_H_INCLUDED

#include "GsApi.h"

#include "GsComponent.h"
#include "GsError.h"

#if defined(__cplusplus)
namespace gsc
{
#endif

/*! \file
 *! \brief Functions for accessing an acquired frame (abstraction of a GenTL buffer).
 */

/*! \brief Handle for a frame object allowing to access properties and contents of an acquired frame.

    \details The frame is an abstraction on top of GenTL buffers. Instead of working with buffers 
    and parts it is easier to work with region and component concepts, since that is what is configured 
    in the device (camera).
   
    Each buffer part contains data corresponding to a specific component in a specific region.
   
    To receive frames from a camera, use the \ref GsFrameGrabberH object.

    Frame grabbed using a \ref GsFrameGrabberH depends on its parent object,
    i.e., to use this object you must ensure the \ref GsFrameGrabberH object
    is not released. */
typedef struct GsFrameT* GsFrameH;

/*! \brief Indicates whether the buffer from the transport layer was considered incomplete. 

    \details If the frame is incomplete the data within the frame may be
    corrupt, e.g., because some packets were not received.
   
    You cannot trust the image data or the metadata unless this function
    returns false!   

    A frame that was ended early (e.g. when using a line-scan-like camera) will not be considered 
    incomplete unless the actually captured image data could not be fully received.

    The function returns \ref GsTrue if the frame was not fully received.

    \param[in] frame Frame object handle.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Query result as a \ref GsBool value.
   */
GS_API GsBool gsFrameIsIncomplete(GsFrameH frame, GsErrorH* pErrorInfo);

/*! \brief Returns the identification number of the frame. 

    \details The sequence of frame ID's from a device's data stream is monotonically increasing
    (unless there are frames dropped on either the device or host side).

    \param[in] frame Frame object handle.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Frame ID value.
   */
GS_API uint64_t gsFrameGetId(GsFrameH frame, GsErrorH* pErrorInfo);

/*! \brief Returns the timestamp of the frame. 

    \details The returned timestamp is the "global" timestamp associated with the underlying GenTL buffer.
    Depending on the camera type there might be other timestamps involved, such as line timestamps
    for a linescan camera.

    The timestamp unit might be device type specific (study camera documentation for details), but for
    SICK devices it is usually nanosecond.

    \param[in] frame Frame object handle.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Timestamp value.
   */
GS_API uint64_t gsFrameGetTimestamp(GsFrameH frame, GsErrorH* pErrorInfo);

/*! \brief Creates handle to the range (3D data) component, if it exists within given frame.

    \details The \ref GsComponentH handle created by a <em>successful</em> call to this function
    must be properly released using \ref gsComponentRelease when not used any more.
    See also \ref sec_api_handles.

    \param[in] frame Frame object handle.
    \param[out] pRange Pointer to receive handle to the component object.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Success of the operation (see also \ref sec_error_handling).
   */
GS_API GsRet gsFrameGetRange(GsFrameH frame, GsComponentH* pRange, GsErrorH* pErrorInfo);

/*! \brief Creates handle to the intensity (2D image) component, if it exists within given frame.

    \details The \ref GsComponentH handle created by a <em>successful</em> call to this function
    must be properly released using \ref gsComponentRelease when not used any more.
    See also \ref sec_api_handles.

    \param[in] frame Frame object handle.
    \param[out] pIntensity Pointer to receive handle to the component object.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Success of the operation (see also \ref sec_error_handling).
   */
GS_API GsRet gsFrameGetIntensity(GsFrameH frame, GsComponentH* pIntensity, GsErrorH* pErrorInfo);

/** \brief Component identifiers for component types used by SICK camera devices. 

    \details Beware that other devices (in particular devices of other vendors) can
    use other component identifiers, or even custom identifiers clashing with 
    the identifiers defined below. 
    */
enum GsComponentIdE
{
  /** Intensity (monochrome or color) of visible light. Standard component type. */
  egsComponentIdIntensity = 1,
  /** Range (distance) data. Standard component type. */
  egsComponentIdRange = 4,
  /** Reflected intensity acquired together with range. Standard component type. */
  egsComponentIdReflectance = 5,
  /** Scatter - data measuring how much light is scattered around the reflected light. Standard component type. */
  egsComponentIdScatter = 7,
  /** Debug component. Used by SICK Ranger/Ruler. */
  egsComponentIdMac0 = 0xFF14,
  /** Debug component. Used by SICK Ranger/Ruler. */
  egsComponentIdMac1 = 0xFF15,
  /** Debug component. Used by SICK Ranger/Ruler. */
  egsComponentIdMac2 = 0xFF16,
  /** Debug component. Used by SICK Ranger/Ruler. */
  egsComponentIdGain = 0xFF17,
  /** Second peak data in multi-scan acquisition. Used by SICK Ranger/Ruler. */
  egsComponentIdPeak2 = 0xFF18,
  /** Raw input from the left imager of a stereo device. Used by SICK Visionary. */
  egsComponentIdLeftImager = 0xFF00,
  /** Raw input from the right imager of a stereo device. Used by SICK Visionary. */
  egsComponentIdRightImager = 0xFF01,
  /** Pseudo-image carrying IMU measurement data. Used by SICK Visionary. */
  egsComponentIdImuBasic = 0xFF02
};

/*! \brief Creates handle to a component identified by its component ID.

    \details The component ID's used by existing SICK camera devices are listed in
    \ref GsComponentIdE enumeration.

    The function provides access to any component type in a uniform way. For the most 
    usual component types, such as range or intensity, dedicated function exist, see
    \ref gsFrameGetRange or \ref gsFrameGetIntensity. In such case, using the dedicated
    function is recommended.
    
    The \ref GsComponentH handle created by a <em>successful</em> call to this function
    must be properly released using \ref gsComponentRelease when not used any more.
    See also \ref sec_api_handles.

    \param[in] frame Frame object handle.
    \param[in] componentId Component identifier of the component to be retrieved.
    \param[out] pComponent Pointer to receive handle to the component object.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Success of the operation (see also \ref sec_error_handling).
   */
GS_API GsRet gsFrameGetComponent(GsFrameH frame, uint16_t componentId, GsComponentH* pComponent, GsErrorH* pErrorInfo);

/*! \brief Releases the frame handle obtained from a previous API call.

    \details After this point, the handle is invalid and cannot be used in any subsequent API call.
    Using it is considered undefined behavior (and can lead to crash).
    See also \ref sec_api_handles.
    Same as with most handle-release calls, the return value and extended error info is provided
    for info purposes, although the application cannot do much with the problem if such function fails
    during the cleanup, except perhaps for logging such problem. See also \ref sec_error_handling.

    \param[in] frame Handle to be released.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Success of the operation (see also \ref sec_error_handling).
    */
GS_API GsRet gsFrameRelease(GsFrameH frame, GsErrorH* pErrorInfo);

#ifdef __cplusplus
} /* end of namespace gsc */
#endif

#endif /* GS_FRAME_H_INCLUDED */
