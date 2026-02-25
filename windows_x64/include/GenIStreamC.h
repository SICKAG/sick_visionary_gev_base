/* Copyright 2025 SICK AG. All rights reserved.
 *
 * Project: GenIStreamC
 * File:    GenIStreamC.h
 * Brief:   GenIStream library C API entry point. */

#ifndef GENISTREAM_C_H_INCLUDED
#define GENISTREAM_C_H_INCLUDED

/*! \file
 *! \brief Main header file (entry point) for the GenIStreamC API.
 */

#include "GsLibrary.h"
#include "GsError.h"
#include "GsString.h"
#include "GsDiscovery.h"
#include "GsDiscoveredCamera.h"
#include "GsCamera.h"
#include "GsParameters.h"
#include "GsFrameGrabber.h"
#include "GsGrabResult.h"
#include "GsFrame.h"
#include "GsComponent.h"
#include "GsStatistics.h"
#include "GsUtilities.h"
#include "GsCameraFile.h"
#include "GsSubscription.h"
#include "GsStringList.h"
#include "GsMemoryBlock.h"

/*! \mainpage GenIStreamC SDK Documentation

The GenIStreamC is an SDK SICK provides to access its GigE Vision & GenICam
based cameras. It builds on top of SICK GenTL Producer for GigE Vision,
SICKGigEVisionTL.cti, and on top of GenICam GenApi reference implementation.

\section sec_introduction Introduction

The GenIStreamC library is intended as an easy to use programming interface
for SICK camera devices compliant with GigE Vision and GenICam standards,
such as the SICK Visionary camera family.

The cameras can be accessed using any GigE Vision and GenICam compliant
libraries available in the market. However, for users without direct access
to such a library, SICK provides the GenIStreamC library as a complete solution,
allowing to control all aspects of GigE Vision & GenICam standard interfaces.

The library itself builds upon SICK's GigE Vision receiver (SICKGigEVisionTL.cti)
exposing its functionality over a standard GenICam GenTL API. Furthermore, the library
also builds upon the GenICam GenApi reference implementation.

\section sec_history History & Variants

The initial version of "GenIStream" library was strictly tailored for SICK Ranger
and Ruler camera families and lots of its API's is specific to those camera
models.

The GenIStreamC library described in this documentation has evolved from that version,
but was modified to be device independent, even if its primary focus is to support
SICK Visionary camera family.

\section sec_c_api C API

The GenIStreamC library provides strictly plain C API, even without any structs.
The goal is to avoid any ABI issues, compiler (and compiler config) dependencies
or dependencies on the debug/release build type. It also allows to create other language 
bindings very easily.

The library can, naturally, be used directly from a C++ project. The usage from C++
is exactly the same as from C, only the entire API is wrapped in a <code>gsc</code> namespace.
The namespace is not shown in the reference documentation.

On top of that, a collection of helper tools (classes and functions) is provided for C++ users
to facilitate the development and streamline some "tedious" aspects of C programming,
such as error handling or API handle lifetime management.

\section sec_api_handles API Handles

The GenIStreamC library consists of a number of <em>objects</em> providing related sets of the API 
functionality. Every such object is represented in the API using a <em>handle</em>.

The GenIStreamC API handle type names always end with uppercase "H", for example \ref GsStringH,
\ref GsDiscoveryH or \ref GsErrorH. Every such handle represents an internal GenIStreamC library resource.
This section describes common rules related to using the handles.

Naming of the handle types, respective functions using those handles, as well as header files declaring those
functions is predictable. For example, the library object responsible for <code>Discovery</code> of devices (cameras)
currently available in the system is represented by handle type \ref GsDiscoveryH. Functions related to this
handle type are grouped in header file <code>GsDiscovery.h</code>. Finally, the discovery-related function names
would follow the pattern <code>gsDiscoveryXyz</code>, for example \ref gsDiscoveryScanForCameras. Naming
of handle, header and functions corresponding to other library objects would follow similar pattern.

Every function takes the handle it operates on as its first parameter - for example, first parameter of
\ref gsDiscoveryScanForCameras is a \ref GsDiscoveryH handle. It is responsibility of the application
to pass always a valid handle to the function, using an invalid handle (such as one already released)
leads to undefined behavior and can crash the application. The GenIStreamC library does not promise
to verify validity of every handle.

To get access to given functionality, the application has to obtain given handle from the library.
Following the <code>Discovery</code> functionality example, the discovery object handle would be
retrieved using \ref gsLibraryGetDiscovery function. Whenever the library returns a new handle
to the application, it allocates corresponding resources. When no more used, every single handle
has to be released by the application using release-function for given handle type, for example
\ref gsDiscoveryRelease for discovery handles. Once released, the handle is invalid and must not
be used any more.

The same rule applies for all obtained handles, including \ref GsErrorH handles carrying extended
error information optionally created when a function fails (see \ref sec_error_handling). Note in particular
that all used handles should be properly released before closing the library (\ref gsLibraryClose),
otherwise their resources might remain dangling. The \ref gsLibraryClose call itself does not release
resources associated with potentially still open handles. We highly recommend to always release the handle
as soon as it is no more used.

Note that in various cases you can request handle for the same functionality multiple times - and you will
obtain multiple handles from the library. In these cases, those handles cannot be expected to be
completely independent each on the other since they point to the same underlying library object (much like
a <code>shared_ptr</code> in C++ standard library). All those handle instances must be explicitly released.

Beware that if a handle-creating function fails, no new handle is created and the handle-output parameter
of given function must not be assumed to contain valid handle. Actually, unlike other output parameters,
with handle outputs the API will attempt to fill the output with invalid handle value (\ref GsInvalidH)
to prevent certain kinds of application errors. We also recommend that the applications initialize any
handles with GsInvalidH before use (and in particular before passing them to handle-creating functions).
The API might highlight if it's not the case in some build configurations, such as in debug builds.

It is not allowed to use any GenIStreamC API functions before the function is initialized using \ref gsLibraryInit.

\section sec_error_handling Error Handling

The error handling is uniform for all functions across the GenIStreamC API.

Most functions return a \ref GsRet value indicating, whether the call was
successful. Although we document meaning of that value, it is recommended
to use the \ref GsOK helper macro to verify if the result indicates success.
\ref GsOK will return <code>true</code> Boolean value if the call was successful.

There is one exception to this rule: trivial getter functions which just read
a value from an object will return the value directly instead of \ref GsRet.
These trivial getters are not expected to fail, unless there is a clear
prerequisite violation on the application side, such as using an invalid
handle in the call. In such (unexpected) case the getter returns a suitable
default value for given data type (such as zero or empty string). Non-trivial
getter functions, where failure can be reasonably expected (for example because
communication with the device/camera is involved), return \ref GsRet
and provide the queried value through an output parameter.

Besides the basic success/failure status for each call, it is also possible
to retrieve extended information about every failure, such as the error message
describing the problem. This rule applies to <em>every single</em> call,
including the getters.

To retrieve extended error information in case of a failure, each GenIStreamC
function provides optional <em>last</em> parameter, <code>GsErrorH* pErrorInfo</code>.
It is a pointer to error object handle, \ref GsErrorH. If the pointer is <code>NULL</code>,
no extended error info is created. If the pointer is not <code>NULL</code> and the function
fails (see \ref GsOK), the function will create an error object carrying additional
information about the failure, in particular the human readable error message, and store
its handle in the location pointed to by the <code>pErrorInfo</code> pointer.

Note that after using it, this handle has to be released using \ref gsErrorRelease same
as any other API handle (see \ref sec_api_handles).

Note also that the extended error info object will be created (and corresponding handle
returned) if and only if given function call fails. If the call is successful, no new
error object will be created and thus no \ref GsErrorH handle stored in the
<code>pErrorInfo</code> parameter.

The information about the error can be queried using functions such as
\ref gsErrorCstr or \ref gsErrorString.

Note that the value of the extended error info handle stored in <code>GsErrorH* pErrorInfo</code>
after the call can be used by itself as an alternative indicator whether the function call
succeeded or failed - instead or together with the function's return value. On top of that, 
it works in all cases, including getter functions which do not provide the elementary \ref GsRet
output. It has also drawbacks, though, because some resources (memory allocation) are associated 
with creation of the extended error info and the handle has to be released afterwards. Thus, if you 
are not interested in the extended info, you might prefer observing the return value only.

Finally, for some API functions such as handle release calls during cleanup, you cannot do much
in your application if they fail - and such calls anyway typically fail only if misused, such as
if you release a handle which is invalid. The library still reports success for these functions
including the optional extended error info, so that the application can detect and for example
log any issues. It is, however, also reasonable to ignore return value of such functions
during application cleanup if you have no reasonable use for it in given context.

Side note: in very rare/unexpected case when something fails when generating the extended error
information fails, the function will return <code>NULL</code> instead of a valid error handle.
It is safe to use such <code>NULL</code> error handle in error-querying functions (unlike with
any other handle types where <code>NULL</code> value is an error).

\section sec_strings Strings

The strings are exchanged through the GenIStreamC API using two mechanisms: pure C null-terminated
string or the \ref GsStringH object (handle).

API functions which pass a string <em>from</em> the application <em>to</em> the GenIStreamC library
are always C null-terminated strings (const char*) for simplicity. The library will always make a copy,
the string can be freed/invalidated as soon as the call returns. Unless documented otherwise for 
a particular API function, the string must be a valid pointer (const char*), <code>NULL</code>
is not a valid input for a string parameter.

Trivial string getter functions which are not expected to fail also return the string directly
as a C null-terminated const char*. Such trivial getters are not expected to fail, except obvious
application mistakes such as use of an invalid handle - in such case such getter returns an empty
string unless documented otherwise. See further discussion related to the trivial getter functions
in \ref sec_error_handling. It is important to understand that lifetime of such null-terminated
strings returned from GenIStreamC library is limited. These strings are always owned by the instance
of the object (handle) being queried. As soon as given object is released or invalidated, the string
should be considered invalid. It might be therefore good idea to make a copy of such string if the
application needs to keep it for a longer period of time, possibly exceeding the string's valid lifetime.

More complex string getter functions, where failures can be expected, return \ref GsRet and the string
is delivered as a \ref GsStringH object. This object always carries a full copy of the string, so it can
be used beyond the lifetime of the original queried object instance.

\section sec_enums Enumerations

The enumerated values are exchanged through the GenIStreamC API as integers (int32_t unless other type
is required for specific reasons). Corresponding enum-type is provided in such cases to define and
document the actual values supported by given enumeration.

The GenIStreamC API enum type names always end with uppercase "E", for example \ref GsAccessStatusE.
The names of individual values follow the pattern egsEnumNameValueName (for example \ref egsAccessStatusBusy),
repeating the enumeration name to avoid eventual name clash among overlapping enumerations.

\section sec_cpp_helpers C++ Helpers

On top of the library itself a small collection of helpers streamlining the use of the library
in C++ projects is provided. It comes as a header-only implementation and is heavily used
within the examples provided for the library.

The helpers focus on repeated tasks like error handling or RAII-like resource management.

Not being direct part of the library, the helpers are not covered by this reference documentation,
the helpers are documented using regular comments in the header itself (\ref GenIStreamCHelpers.hpp)
and in the examples (mainly \ref TutorialGenIStreamC.cpp).

\section sec_examples Examples

A collection of source code examples is provided with the GenIStreamC library.

The tutorial example, \ref TutorialGenIStreamC.cpp, provides extensive explanations of the intended
use of the library. It is focused primarily on SICK Visionary cameras and describes all important
aspects of their use from GenIStream. The general principles would remain the same when used with
other camera types - although of course the device-specific feature configuration calls would have
to be adjusted.

*/

/** \example TutorialGenIStreamC.cpp

Extensive example showing how to access SICK Visionary cameras using the GenIStreamC library.
*/

/** \example GenIStreamCHelpers.hpp

Small collection of helpers streamlining use of the library in C++ projects.
*/

#endif /* GENISTREAM_C_H_INCLUDED */
