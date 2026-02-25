/* Copyright 2025 SICK AG. All rights reserved.
 *
 * Project: GenIStreamC
 * File:    GsComponent.h
 * Brief:   Functions for accessing a component of a frame (possibly containing multiple image/data components). */

#ifndef GS_COMPONENT_H_INCLUDED
#define GS_COMPONENT_H_INCLUDED

#include "GsApi.h"

#include "GsError.h"

#if defined(__cplusplus)
namespace gsc
{
#endif

/*! \file
 *! \brief Functions for accessing a component of a frame (possibly containing multiple image/data components).
 */

/*! \brief Handle for a component object allowing to access properties and data of a frame component.

    \details A frame can, depending on the camera model and configuration, carry multiple data components
    (for example range and intensity data of a 3D camera).
    
    In the most usual case the component object corresponds to the concept of an "image", i.e., an abstraction of
    a raster of pixels. It carries image data, possibly in several channels, and
    information about the data such as size and pixel format.

    It it also an abstraction of the GenICam component concept, hence the name of
    the interface.

    Some pixel formats are divided into channels and transmitted separately,
    rather than interleaved. Their data must then be accessed separately with
    different data pointers. This is the case for "planar" pixel formats.

    The component object depends on its parents, \ref GsFrameH object and
    \ref GsFrameGrabberH object, i.e., to use the component, you must ensure these are
    not released. Otherwise the underlying buffer may have been deallocated or re-used
    by GenTL for a new frame, i.e., the data may have been replaced. */
typedef struct GsComponentT* GsComponentH;

/*! \brief Queries the width of the component in pixels.

    \param[in] component Component object handle.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Width of the component in pixels.
   */
GS_API size_t gsComponentGetWidth(GsComponentH component, GsErrorH* pErrorInfo);

/*! \brief Queries the delivered height of the component in pixels.

    \details For snapshot based cameras the delivered height equals the actual height configured
    on the device. For line scan based cameras, the actual delivered height can be lower than
    the configured maximal height if the frame is stopped before capturing the maximal line count.

    \param[in] component Component object handle.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Delivered height of the component in pixels.
   */
GS_API size_t gsComponentGetDeliveredHeight(GsComponentH component, GsErrorH* pErrorInfo);

/*! \brief Queries the pixel format of the component.

    \details Pixel formats are 32-bit values standardized by the GenICam PFNC standard.
    The function reports the raw PFNC standard identifier directly. A header file listing
    all standard PFNC formats (and providing few additional helpers) is provided together 
    with this library. Refer to the documentation of each respective camera model to understand
    which formats to expect.

    \param[in] component Component object handle.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Pixel format of the component (its standard PFNC identifier).
   */
GS_API uint32_t gsComponentGetPixelFormat(GsComponentH component, GsErrorH* pErrorInfo);

/*! \brief Queries the pointer to the component's pixel data.

    \details Intended for the typical case when all pixel data is delivered in a single buffer.
    In the specific case when a "planar" pixel format is used, the corresponding variant
    of this function should be used to query data pointer per channel.

    It is recommended to always verify the returned pointer validity before use.

    \param[in] component Component object handle.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Pointer to the component's pixel data.
   */
GS_API const void* gsComponentGetData(GsComponentH component, GsErrorH* pErrorInfo);

/*! \brief The size (in bytes) of the data delivered from the camera.

    \details For multi-channel components this is the size of one of the channels.

    \param[in] component Component object handle.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Delivered size of the component in bytes.
   */
GS_API size_t gsComponentGetDeliveredDataSize(GsComponentH component, GsErrorH* pErrorInfo);

/*! \brief Releases the component handle obtained from a previous API call.

    \details After this point, the handle is invalid and cannot be used in any subsequent API call.
    Using it is considered undefined behavior (and can lead to crash).
    See also \ref sec_api_handles.
    Same as with most handle-release calls, the return value and extended error info is provided
    for info purposes, although the application cannot do much with the problem if such function fails
    during the cleanup, except perhaps for logging such problem. See also \ref sec_error_handling.

    \param[in] component Handle to be released.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Success of the operation (see also \ref sec_error_handling).
    */
GS_API GsRet gsComponentRelease(GsComponentH component, GsErrorH* pErrorInfo);

#ifdef __cplusplus
} /* end of namespace gsc */
#endif

#endif /* GS_COMPONENT_H_INCLUDED */
