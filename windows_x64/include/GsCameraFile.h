/* Copyright 2025 SICK AG. All rights reserved.
 *
 * Project: GenIStreamC
 * File:    GsCameraFile.h
 * Brief:   Functions for accessing camera files. */

#ifndef GS_CAMERA_FILE_H_INCLUDED
#define GS_CAMERA_FILE_H_INCLUDED

#include "GsApi.h"

#include "GsMemoryBlock.h"
#include "GsError.h"

#if defined(__cplusplus)
namespace gsc
{
#endif

/*! \file
 *! \brief Functions for accessing camera files (using GenICam File Access protocol).
 */

/*! \brief Handle for a camera file object for acessing files on a camera (see also \ref sec_api_handles).

    \details The files are accessed by means of standard GenICam File Access protocol. */
typedef struct GsCameraFileT* GsCameraFileH;

/*! \brief Checks if the file is currently readable.

    \details The file must be readable so that it can be retrieved from the camera.

    \param[in] file Camera file object handle.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Query result as a \ref GsBool value.
    */
GS_API GsBool gsCameraFileIsReadable(GsCameraFileH file, GsErrorH* pErrorInfo);

/*! \brief Retrieves the file from camera and saves a camera file to required path on host filesystem.

    \details The file must be readable (see \ref gsCameraFileIsReadable).

    \param[in] file Camera file object handle.
    \param[in] pDestinationPath Path where to save the camera file.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Query result as a \ref GsBool value.
    */
GS_API GsRet gsCameraFileRetrieveFromCamera(GsCameraFileH file, const char* pDestinationPath, GsErrorH* pErrorInfo);

/*! \brief Retrieves the contents of the camera file.

    \details The file must be readable (see \ref gsCameraFileIsReadable).

    The content is retrieved as a memory block (\ref GsMemoryBlockH).

    The \ref GsMemoryBlockH handle created by a <em>successful</em> call to this function
    must be properly released using \ref gsMemoryBlockRelease when not used any more.
    See also \ref sec_api_handles.

    \param[in] file Camera file object handle.
    \param[out] pFileContent Pointer to receive handle to the memory block object.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Query result as a \ref GsBool value.
    */
GS_API GsRet gsCameraFileRetrieveContentFromCamera(GsCameraFileH file,
                                                   GsMemoryBlockH* pFileContent,
                                                   GsErrorH* pErrorInfo);

/*! \brief Releases the camera file handle obtained from a previous API call.

    \details After this point, the handle is invalid and cannot be used in any subsequent API call.
    Using it is considered undefined behavior (and can lead to crash).
    See also \ref sec_api_handles.
    Same as with most handle-release calls, the return value and extended error info is provided
    for info purposes, although the application cannot do much with the problem if such function fails
    during the cleanup, except perhaps for logging such problem. See also \ref sec_error_handling.

    \param[in] file Handle to be released.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Success of the operation (see also \ref sec_error_handling).
    */
GS_API GsRet gsCameraFileRelease(GsCameraFileH file, GsErrorH* pErrorInfo);

#ifdef __cplusplus
} /* end of namespace gsc */
#endif

#endif /* GS_CAMERA_FILE_H_INCLUDED */
