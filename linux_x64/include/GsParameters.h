/* Copyright 2025 SICK AG. All rights reserved.
 *
 * Project: GenIStreamC
 * File:    GsParameters.h
 * Brief:   Functions for reading and writing parameters. */

#ifndef GS_PARAMETERS_H_INCLUDED
#define GS_PARAMETERS_H_INCLUDED

#include "GsApi.h"

#include "GsSubscription.h"
#include "GsString.h"
#include "GsStringList.h"
#include "GsError.h"

#if defined(__cplusplus)
namespace gsc
{
#endif

/*! \file
 *! \brief Functions for reading and writing parameters.
 */

/*! \brief Handle for a parameters object for reading and writing parameters (see also \ref sec_api_handles).

    \details The parameters are identified with strings which
    allow you to access any parameter by name. Note that this object depends on its parent objects whose
    parameters it is controlling, typically \ref GsCameraH object, i.e., to use
    this object you must ensure the parent (camera) object is connected and not released. */
typedef struct GsParametersT* GsParametersH;

/*! \brief Retrieves value of an integer parameter.

    \param[in] parameters Parameters object handle.
    \param[in] pParamName Name of the integer parameter to access.
    \param[out] pParamValue Pointer to receive the parameter value.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Success of the operation (see also \ref sec_error_handling).
    */
GS_API GsRet gsParametersGetInt(GsParametersH parameters,
                                const char* pParamName,
                                int64_t* pParamValue,
                                GsErrorH* pErrorInfo);

/*! \brief Retrieves value of a floating point (double precision) parameter.

    \param[in] parameters Parameters object handle.
    \param[in] pParamName Name of the floating point parameter to access.
    \param[out] pParamValue Pointer to receive the parameter value.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Success of the operation (see also \ref sec_error_handling).
    */
GS_API GsRet gsParametersGetFloat(GsParametersH parameters,
                                  const char* pParamName,
                                  double* pParamValue,
                                  GsErrorH* pErrorInfo);

/*! \brief Retrieves value of a string parameter.

    \details The \ref GsStringH handle created by a <em>successful</em> call to this function
    must be properly released using \ref gsStringRelease when not used any more.
    See also \ref sec_api_handles.

    \param[in] parameters Parameters object handle.
    \param[in] pParamName Name of the string parameter to access.
    \param[out] pParamValue Pointer to receive handle to the string object carrying the parameter value.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Success of the operation (see also \ref sec_error_handling).
    */
GS_API GsRet gsParametersGetString(GsParametersH parameters,
                                   const char* pParamName,
                                   GsStringH* pParamValue,
                                   GsErrorH* pErrorInfo);

/*! \brief Retrieves value of a Boolean parameter.

    \param[in] parameters Parameters object handle.
    \param[in] pParamName Name of the Boolean parameter to access.
    \param[out] pParamValue Pointer to receive the parameter value (as \ref GsBool).
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Success of the operation (see also \ref sec_error_handling).
    */
GS_API GsRet gsParametersGetBool(GsParametersH parameters,
                                 const char* pParamName,
                                 GsBool* pParamValue,
                                 GsErrorH* pErrorInfo);

/*! \brief Retrieves value of an enumeration parameter (as a string).

    \details The \ref GsStringH handle created by a <em>successful</em> call to this function
    must be properly released using \ref gsStringRelease when not used any more.
    See also \ref sec_api_handles.

    \param[in] parameters Parameters object handle.
    \param[in] pParamName Name of the enumeration parameter to access.
    \param[out] pParamValue Pointer to receive handle to the string object carrying the parameter value.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Success of the operation (see also \ref sec_error_handling).
    */
GS_API GsRet gsParametersGetEnum(GsParametersH parameters,
                                 const char* pParamName,
                                 GsStringH* pParamValue,
                                 GsErrorH* pErrorInfo);

/*! \brief Retrieves value of a parameter as a string, regardless of the parameter type.

    \details This function is suitable for example for storing and retrieving (together with
    \ref gsParametersSetValueFromString) the configuration to/from a config-file.
    
    The \ref GsStringH handle created by a <em>successful</em> call to this function
    must be properly released using \ref gsStringRelease when not used any more.
    See also \ref sec_api_handles.

    \param[in] parameters Parameters object handle.
    \param[in] pParamName Name of the parameter to access.
    \param[out] pParamValue Pointer to receive handle to the string object carrying the parameter value.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Success of the operation (see also \ref sec_error_handling).
    */
GS_API GsRet gsParametersGetValueAsString(GsParametersH parameters,
                                          const char* pParamName,
                                          GsStringH* pParamValue,
                                          GsErrorH* pErrorInfo);

/*! \brief Sets value of an integer parameter.

    \param[in] parameters Parameters object handle.
    \param[in] pParamName Name of the integer parameter to access.
    \param[in] paramValue Required value of the integer parameter to be set.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Success of the operation (see also \ref sec_error_handling).
    */
GS_API GsRet gsParametersSetInt(GsParametersH parameters,
                                const char* pParamName,
                                int64_t paramValue,
                                GsErrorH* pErrorInfo);

/*! \brief Sets value of a floating point (double precision) parameter.

    \param[in] parameters Parameters object handle.
    \param[in] pParamName Name of the floating point parameter to access.
    \param[in] paramValue Required value of the floating point parameter to be set.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Success of the operation (see also \ref sec_error_handling).
    */
GS_API GsRet gsParametersSetFloat(GsParametersH parameters,
                                  const char* pParamName,
                                  double paramValue,
                                  GsErrorH* pErrorInfo);

/*! \brief Sets value of a string parameter.

    \param[in] parameters Parameters object handle.
    \param[in] pParamName Name of the string parameter to access.
    \param[in] pParamValue Required value of the string parameter to be set.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Success of the operation (see also \ref sec_error_handling).
    */
GS_API GsRet gsParametersSetString(GsParametersH parameters,
                                   const char* pParamName,
                                   const char* pParamValue,
                                   GsErrorH* pErrorInfo);

/*! \brief Sets value of a Boolean parameter.

    \param[in] parameters Parameters object handle.
    \param[in] pParamName Name of the Boolean parameter to access.
    \param[in] paramValue Required value of the Boolean parameter (as \ref GsBool) to be set.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Success of the operation (see also \ref sec_error_handling).
    */
GS_API GsRet gsParametersSetBool(GsParametersH parameters,
                                 const char* pParamName,
                                 GsBool paramValue,
                                 GsErrorH* pErrorInfo);

/*! \brief Sets value of an enumeration parameter.

    \param[in] parameters Parameters object handle.
    \param[in] pParamName Name of the enumeration parameter to access.
    \param[in] pParamValue Required value of the enumeration parameter (as a string) to be set.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Success of the operation (see also \ref sec_error_handling).
    */
GS_API GsRet gsParametersSetEnum(GsParametersH parameters,
                                 const char* pParamName,
                                 const char* pParamValue,
                                 GsErrorH* pErrorInfo);

/*! \brief Executes a command parameter.

    \param[in] parameters Parameters object handle.
    \param[in] pParamName Name of the command parameter to access.
    \param[in] waitForCompletion Indicates whether the operation should block until the command execution is finished.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Success of the operation (see also \ref sec_error_handling).
    */
GS_API GsRet gsParametersExecuteCommand(GsParametersH parameters,
                                        const char* pParamName,
                                        GsBool waitForCompletion,
                                        GsErrorH* pErrorInfo);

/*! \brief Sets value of a parameter from it string representation, regardless of the parameter type.

    \details This function is suitable for example for storing and retrieving (together with
    \ref gsParametersGetValueAsString) the configuration to/from a config-file.

    \param[in] parameters Parameters object handle.
    \param[in] pParamName Name of the parameter to access.
    \param[in] pParamValue Required value of the parameter to be set (in string representation).
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Success of the operation (see also \ref sec_error_handling).
    */
GS_API GsRet gsParametersSetValueFromString(GsParametersH parameters,
                                            const char* pParamName,
                                            const char* pParamValue,
                                            GsErrorH* pErrorInfo);

/*! \brief Retrieves min allowed value of an integer parameter.

    \param[in] parameters Parameters object handle.
    \param[in] pParamName Name of the integer parameter to access.
    \param[out] pMinValue Pointer to receive the min parameter value.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Success of the operation (see also \ref sec_error_handling).
    */
GS_API GsRet gsParametersGetIntMin(GsParametersH parameters,
                                   const char* pParamName,
                                   int64_t* pMinValue,
                                   GsErrorH* pErrorInfo);

/*! \brief Retrieves max allowed value of an integer parameter.

    \param[in] parameters Parameters object handle.
    \param[in] pParamName Name of the integer parameter to access.
    \param[out] pMaxValue Pointer to receive the max parameter value.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Success of the operation (see also \ref sec_error_handling).
    */
GS_API GsRet gsParametersGetIntMax(GsParametersH parameters,
                                   const char* pParamName,
                                   int64_t* pMaxValue,
                                   GsErrorH* pErrorInfo);

/*! \brief Retrieves min allowed value of a floating point (double precision) parameter.

    \param[in] parameters Parameters object handle.
    \param[in] pParamName Name of the floating point parameter to access.
    \param[out] pMinValue Pointer to receive the min parameter value.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Success of the operation (see also \ref sec_error_handling).
    */
GS_API GsRet gsParametersGetFloatMin(GsParametersH parameters,
                                     const char* pParamName,
                                     double* pMinValue,
                                     GsErrorH* pErrorInfo);

/*! \brief Retrieves max allowed value of a floating point (double precision) parameter.

    \param[in] parameters Parameters object handle.
    \param[in] pParamName Name of the floating point parameter to access.
    \param[out] pMaxValue Pointer to receive the max parameter value.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Success of the operation (see also \ref sec_error_handling).
    */
GS_API GsRet gsParametersGetFloatMax(GsParametersH parameters,
                                     const char* pParamName,
                                     double* pMaxValue,
                                     GsErrorH* pErrorInfo);

/*! \brief Retrieves enum entries of an enumeration parameter (as a list of strings).

    \details The showAll parameter allows to control whether symbolic names of all the enum entries supported by given
    enumeration are returned (when the parameter is GsTrue) or only those currently available at the time
    the function is called (when the parameter is GsFalse).
    
    The \ref GsStringListH handle created by a <em>successful</em> call to this function
    must be properly released using \ref gsStringListRelease when not used any more.
    See also \ref sec_api_handles.

    \param[in] parameters Parameters object handle.
    \param[in] pParamName Name of the enumeration parameter to access.
    \param[in] showAll Flag controlling whether all or just currently available enum entries are reported.
    \param[out] pListOfEntries Pointer to receive handle to the string list object carrying the enum entries.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Success of the operation (see also \ref sec_error_handling).
    */
GS_API GsRet gsParametersGetEnumEntries(GsParametersH parameters,
                                        const char* pParamName,
                                        GsBool showAll,
                                        GsStringListH* pListOfEntries,
                                        GsErrorH* pErrorInfo);

/*! \brief Checks if the parameter is implemented. 

    \details GsFalse for non-existing parameter. This value is static and will not change.
    Provided as a pure getter (returns the value directly), falling back to GsFalse in case of any error.

    \param[in] parameters Parameters object handle.
    \param[in] pParamName Name of the parameter to access.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Query result as a \ref GsBool value.
    */
GS_API GsBool gsParametersIsImplemented(GsParametersH parameters, const char* pParamName, GsErrorH* pErrorInfo);

/*! \brief Checks if the parameter is available (and implemented). 

    \details GsFalse for non-existing parameter. This value is dynamic and can change, given changes to other parameters.
    Provided as a pure getter (returns the value directly), falling back to GsFalse in case of any error.

    \param[in] parameters Parameters object handle.
    \param[in] pParamName Name of the parameter to access.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Query result as a \ref GsBool value.
    */
GS_API GsBool gsParametersIsAvailable(GsParametersH parameters, const char* pParamName, GsErrorH* pErrorInfo);

/*! \brief Checks if the parameter is currently readable (has read-only or read-write access mode). 

    \details GsFalse for non-existing parameter. This value is dynamic and can change, given changes to other parameters.
    Provided as a pure getter (returns the value directly), falling back to GsFalse in case of any error.

    \param[in] parameters Parameters object handle.
    \param[in] pParamName Name of the parameter to access.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Query result as a \ref GsBool value.
    */
GS_API GsBool gsParametersIsReadable(GsParametersH parameters, const char* pParamName, GsErrorH* pErrorInfo);

/*! \brief Checks if the parameter is currently writable (has write-only or read-write access mode). 

    \details GsFalse for non-existing parameter. This value is dynamic and can change, given changes to other parameters.
    Provided as a pure getter (returns the value directly), falling back to GsFalse in case of any error.

    \param[in] parameters Parameters object handle.
    \param[in] pParamName Name of the parameter to access.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Query result as a \ref GsBool value.
    */
GS_API GsBool gsParametersIsWritable(GsParametersH parameters, const char* pParamName, GsErrorH* pErrorInfo);

/*! \brief Checks if the enum entry is implemented. 

    \details GsFalse for non-existing enum entry. This value is static and will not change.
    Provided as a pure getter (returns the value directly), falling back to GsFalse in case of any error.

    \param[in] parameters Parameters object handle.
    \param[in] pEnumName Name of the enumeration parameter to access.
    \param[in] pEntryName Name of the enum entry within the enumeration.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Query result as a \ref GsBool value.
    */
GS_API GsBool gsParametersIsImplementedEnumEntry(GsParametersH parameters,
                                                 const char* pEnumName,
                                                 const char* pEntryName,
                                                 GsErrorH* pErrorInfo);

/*! \brief Checks if the enum entry is available (and implemented). 

    \details GsFalse for non-existing enum entry. This value is dynamic and can change, given changes to other parameters.
    Provided as a pure getter (returns the value directly), falling back to GsFalse in case of any error.

    \param[in] parameters Parameters object handle.
    \param[in] pEnumName Name of the enumeration parameter to access.
    \param[in] pEntryName Name of the enum entry within the enumeration.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Query result as a \ref GsBool value.
    */
GS_API GsBool gsParametersIsAvailableEnumEntry(GsParametersH parameters,
                                               const char* pEnumName,
                                               const char* pEntryName,
                                               GsErrorH* pErrorInfo);

/*! \brief Function pointer type of the callback for asynchronous parameter invalidation notifications.

    \details The notification can be registered using \ref gsParametersSubscribeToInvalidation - its
    documentation provides further instructions and warnings.

    Besides the name of the parameter being invalidated, the user defined context data pointer specified
    (if any) when subscribing is also passed to the callback.

    \param[in] pParamName Name of the invalidated parameter.
    \param[in] pContext User defined context data associated with the subscription.
   */
typedef void (*GsNodeInvalidationCallback)(const char* pParamName, void* pContext);

/*! \brief Subscribes to get asynchronous notification when a parameter is invalidated.

    \details Invalidation can occur when the value of a parameter is set (not necessarily changed) 
    or invalidated because it depends on another parameter that is invalidated.

    When the returned subscription object is released, unsubscription occurs and notifications end.

    The callback function pointer must be of type \ref GsNodeInvalidationCallback. The pContext 
    parameter allows user to associate any user-defined context data with every subscription intance, 
    it will be passed as is to each invocation of the callback. The context data, if any, remain
    in ownership of the caller.

    \warning The callback function may be invoked from a different thread context! The user must ensure
    thread safety when handling the call.

    \warning If using the API from C++, ensure that the callback code does not throw any exceptions
    across the API boundary.

    \warning Beware that changing a node from the callback function may cause changes that trigger another
    invocation of the same callback function. You need to handle this possibility to avoid infinite
    loops or other problems with re-entrant code.

    The \ref GsSubscriptionH handle created by a <em>successful</em> call to this function
    must be properly released using \ref gsSubscriptionRelease when not used any more.
    See also \ref sec_api_handles.

    \param[in] parameters Parameters object handle.
    \param[in] pParamName Name of the parameter to monitor.
    \param[in] pCallback Pointer to the callback function to invoke (type \ref GsNodeInvalidationCallback).
    \param[in] pContext User defined context data to be associated with the subscription.
    \param[out] pSubscription Pointer to receive handle to the subscription object.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Success of the operation (see also \ref sec_error_handling).
   */
GS_API GsRet gsParametersSubscribeToInvalidation(GsParametersH parameters,
                                                 const char* pParamName,
                                                 GsNodeInvalidationCallback pCallback,
                                                 void* pContext,
                                                 GsSubscriptionH* pSubscription,
                                                 GsErrorH* pErrorInfo);

/*! \brief Releases the parameters handle obtained from a previous API call.

    \details After this point, the handle is invalid and cannot be used in any subsequent API call.
    Using it is considered undefined behavior (and can lead to crash).
    See also \ref sec_api_handles.
    Same as with most handle-release calls, the return value and extended error info is provided
    for info purposes, although the application cannot do much with the problem if such function fails
    during the cleanup, except perhaps for logging such problem. See also \ref sec_error_handling.

    \param[in] parameters Handle to be released.
    \param[out] pErrorInfo Optional pointer to receive extended error info (see also \ref sec_error_handling).
    \return Success of the operation (see also \ref sec_error_handling).
    */
GS_API GsRet gsParametersRelease(GsParametersH parameters, GsErrorH* pErrorInfo);

#ifdef __cplusplus
} /* end of namespace gsc */
#endif

#endif /* GS_PARAMETERS_H_INCLUDED */
