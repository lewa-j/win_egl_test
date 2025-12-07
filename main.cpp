
#include <stdio.h>
#include <inttypes.h>
#include <vector>
#define EGL_EGL_PROTOTYPES 0
#include <EGL/egl.h>
#include <EGL/eglext.h>

PFNEGLGETERRORPROC eglGetError;
PFNEGLGETDISPLAYPROC eglGetDisplay;
PFNEGLINITIALIZEPROC eglInitialize;
PFNEGLTERMINATEPROC eglTerminate;
PFNEGLQUERYSTRINGPROC eglQueryString;
PFNEGLGETPROCADDRESSPROC eglGetProcAddress;
PFNEGLGETCONFIGSPROC eglGetConfigs;
PFNEGLCHOOSECONFIGPROC eglChooseConfig;
PFNEGLGETCONFIGATTRIBPROC eglGetConfigAttrib;
PFNEGLCREATECONTEXTPROC eglCreateContext;
PFNEGLDESTROYCONTEXTPROC eglDestroyContext;
PFNEGLMAKECURRENTPROC eglMakeCurrent;
PFNEGLQUERYCONTEXTPROC eglQueryContext;
PFNEGLCREATEWINDOWSURFACEPROC eglCreateWindowSurface;
PFNEGLCREATEPBUFFERSURFACEPROC eglCreatePbufferSurface;
PFNEGLDESTROYSURFACEPROC eglDestroySurface;
PFNEGLQUERYSURFACEPROC eglQuerySurface;
PFNEGLSWAPBUFFERSPROC eglSwapBuffers;

//1.5
PFNEGLGETPLATFORMDISPLAYPROC eglGetPlatformDisplay;
//EGL_EXT_platform_base
PFNEGLGETPLATFORMDISPLAYEXTPROC eglGetPlatformDisplayEXT;
//EGL_KHR_debug
PFNEGLDEBUGMESSAGECONTROLKHRPROC eglDebugMessageControlKHR;
//EGL_EXT_device_query
PFNEGLQUERYDEVICESTRINGEXTPROC eglQueryDeviceStringEXT;
PFNEGLQUERYDISPLAYATTRIBEXTPROC eglQueryDisplayAttribEXT;
//EGL_EXT_device_enumeration
PFNEGLQUERYDEVICESEXTPROC eglQueryDevicesEXT;
//EGL_MESA_query_driver
PFNEGLGETDISPLAYDRIVERCONFIGPROC eglGetDisplayDriverConfig;
PFNEGLGETDISPLAYDRIVERNAMEPROC eglGetDisplayDriverName;

HMODULE eglLib = 0;

int loadEgl()
{
	eglLib = LoadLibraryA("libEGL.dll");
	printf("LoadLibrary(\"libEGL.dll\") %p\n", eglLib);
	if (!eglLib)
		return -1;

	auto getProc = [](const char *name)
		{
			auto p = GetProcAddress(eglLib, name);
			printf("%p %s\n", p, name);
			return p;
		};

	eglGetError = (PFNEGLGETERRORPROC)getProc("eglGetError");
	eglGetDisplay = (PFNEGLGETDISPLAYPROC)getProc("eglGetDisplay");
	eglInitialize = (PFNEGLINITIALIZEPROC)getProc("eglInitialize");
	eglTerminate = (PFNEGLTERMINATEPROC)getProc("eglTerminate");
	eglQueryString = (PFNEGLQUERYSTRINGPROC)getProc("eglQueryString");
	eglGetProcAddress = (PFNEGLGETPROCADDRESSPROC)getProc("eglGetProcAddress");
	eglGetConfigs = (PFNEGLGETCONFIGSPROC)getProc("eglGetConfigs");
	eglChooseConfig = (PFNEGLCHOOSECONFIGPROC)getProc("eglChooseConfig");
	eglGetConfigAttrib = (PFNEGLGETCONFIGATTRIBPROC)getProc("eglGetConfigAttrib");
	eglCreateContext = (PFNEGLCREATECONTEXTPROC)getProc("eglCreateContext");
	eglDestroyContext = (PFNEGLDESTROYCONTEXTPROC)getProc("eglDestroyContext");
	eglMakeCurrent = (PFNEGLMAKECURRENTPROC)getProc("eglMakeCurrent");
	eglQueryContext = (PFNEGLQUERYCONTEXTPROC)getProc("eglQueryContext");
	eglCreateWindowSurface = (PFNEGLCREATEWINDOWSURFACEPROC)getProc("eglCreateWindowSurface");
	eglCreatePbufferSurface = (PFNEGLCREATEPBUFFERSURFACEPROC)getProc("eglCreatePbufferSurface");
	eglDestroySurface = (PFNEGLDESTROYSURFACEPROC)getProc("eglDestroySurface");
	eglQuerySurface = (PFNEGLQUERYSURFACEPROC)getProc("eglQuerySurface");
	eglSwapBuffers = (PFNEGLSWAPBUFFERSPROC)getProc("eglSwapBuffers");

	return 0;
}

void unloadEgl()
{
	//auto r = FreeLibrary(eglLib);
	//printf("FreeLibrary %d\n", r);
	eglLib = 0;
}

#define X(name) case EGL_##name: return #name;
const char* egl_error_str(EGLenum error)
{
	switch (error)
	{
		X(SUCCESS)
		X(NOT_INITIALIZED)
		X(BAD_ACCESS)
		X(BAD_ALLOC)
		X(BAD_ATTRIBUTE)
		X(BAD_CONTEXT)
		X(BAD_CONFIG)
		X(BAD_CURRENT_SURFACE)
		X(BAD_DISPLAY)
		X(BAD_SURFACE)
		X(BAD_MATCH)
		X(BAD_PARAMETER)
		X(BAD_NATIVE_PIXMAP)
		X(BAD_NATIVE_WINDOW)
		X(CONTEXT_LOST)

	}
	return "???";
}

const char *egl_msg_type_str(EGLint messageType)
{
	switch (messageType)
	{
		X(DEBUG_MSG_CRITICAL_KHR)
		X(DEBUG_MSG_ERROR_KHR)
		X(DEBUG_MSG_WARN_KHR)
		X(DEBUG_MSG_INFO_KHR)
	}
	return "???";
}
#undef X

void EGLAPIENTRY debugCallbackEgl(EGLenum error, const char *command, EGLint messageType, EGLLabelKHR threadLabel, EGLLabelKHR objectLabel, const char *message)
{
	printf("EGL: %s (%X) cm %s tp %s (%X) msg: %s\n", egl_error_str(error), error, command, egl_msg_type_str(messageType), messageType, message);
}

int testEglDisplay(EGLDisplay dpy)
{
	printf("gisplay %p\n", dpy);
	if (!dpy)
	{
		return -1;
	}

	EGLint ver[2];
	EGLBoolean r = eglInitialize(dpy, ver, ver + 1);
	printf("%d egl init %d.%d\n", r, ver[0], ver[1]);
	if (!r)
		return -1;

	const char *displayExtensions = eglQueryString(dpy, EGL_EXTENSIONS);
	printf("EGL_VENDOR %s\n", eglQueryString(dpy, EGL_VENDOR));
	printf("EGL_VERSION %s\n", eglQueryString(dpy, EGL_VERSION));
	printf("EGL_EXTENSIONS %s\n", displayExtensions);
	printf("EGL_CLIENT_APIS %s\n", eglQueryString(dpy, EGL_CLIENT_APIS));

	bool have_MESA_query_driver = false;

	have_MESA_query_driver = strstr(displayExtensions, "EGL_MESA_query_driver") != nullptr;

	if (have_MESA_query_driver)
	{
		printf("EGL_MESA_query_driver\n");
		eglGetDisplayDriverConfig = (PFNEGLGETDISPLAYDRIVERCONFIGPROC)eglGetProcAddress("eglGetDisplayDriverConfig");
		eglGetDisplayDriverName = (PFNEGLGETDISPLAYDRIVERNAMEPROC)eglGetProcAddress("eglGetDisplayDriverName");
		printf("%p eglGetDisplayDriverConfig\n", eglGetDisplayDriverConfig);
		printf("%p eglGetDisplayDriverName\n", eglGetDisplayDriverName);

		printf("driver name %s\n", eglGetDisplayDriverName(dpy));
		//printf("driver config %s\n", eglGetDisplayDriverConfig(dpy));
	}

	//EGL_EXT_device_query
	if (eglQueryDisplayAttribEXT)
	{
		EGLAttrib val = 0;
		r = eglQueryDisplayAttribEXT(dpy, EGL_DEVICE_EXT, &val);
		printf("%d eglQueryDisplayAttribEXT EGL_DEVICE_EXT %" PRIXPTR "\n", r, val);
	}

	r = eglTerminate(dpy);
	printf("eglTerminate %d\n\n", r);
	return 0;
}

int initEgl()
{
	eglGetPlatformDisplay = (PFNEGLGETPLATFORMDISPLAYPROC)eglGetProcAddress("eglGetPlatformDisplay");
	printf("%p eglGetPlatformDisplay (1.5)\n", eglGetPlatformDisplay);

	bool have_EXT_client_extensions = false;
	bool have_EXT_platform_base = false;
	bool have_MESA_platform_surfaceless = false;
	bool have_KHR_debug = false;

	const char *clientExtensions = eglQueryString(EGL_NO_DISPLAY, EGL_EXTENSIONS);
	printf("egl client ext %s\n", clientExtensions);
	if (clientExtensions && eglGetError() == EGL_SUCCESS)
	{
		have_EXT_client_extensions = true;
		have_EXT_platform_base = strstr(clientExtensions, "EGL_EXT_platform_base") != nullptr;
		have_MESA_platform_surfaceless = strstr(clientExtensions, "EGL_MESA_platform_surfaceless") != nullptr;
		have_KHR_debug = strstr(clientExtensions, "EGL_KHR_debug") != nullptr;
	}

	if (have_KHR_debug)
	{
		printf("EGL_KHR_debug\n");
		eglDebugMessageControlKHR = (PFNEGLDEBUGMESSAGECONTROLKHRPROC)eglGetProcAddress("eglDebugMessageControlKHR");
		printf("%p eglDebugMessageControlKHR\n", eglDebugMessageControlKHR);

		EGLAttrib attribs[5]{
			EGL_DEBUG_MSG_WARN_KHR, EGL_TRUE,
			EGL_DEBUG_MSG_INFO_KHR, EGL_TRUE,
			EGL_NONE };
		eglDebugMessageControlKHR(debugCallbackEgl, attribs);
	}

	printf("client EGL_VERSION %s\n", eglQueryString(EGL_NO_DISPLAY, EGL_VERSION));
	printf("error %X\n", eglGetError());

	if (have_EXT_platform_base)
	{
		printf("EGL_EXT_platform_base\n");
		eglGetPlatformDisplayEXT = (PFNEGLGETPLATFORMDISPLAYEXTPROC)eglGetProcAddress("eglGetPlatformDisplayEXT");
		printf("%p eglGetPlatformDisplayEXT\n", eglGetPlatformDisplayEXT);
	}

	//EGL_EXT_device_query
	printf("EGL_EXT_device_query\n");
	eglQueryDisplayAttribEXT = (PFNEGLQUERYDISPLAYATTRIBEXTPROC)eglGetProcAddress("eglQueryDisplayAttribEXT");
	printf("%p eglQueryDisplayAttribEXT\n", eglQueryDisplayAttribEXT);
	eglQueryDeviceStringEXT = (PFNEGLQUERYDEVICESTRINGEXTPROC)eglGetProcAddress("eglQueryDeviceStringEXT");
	printf("%p eglQueryDeviceStringEXT \n", eglQueryDeviceStringEXT);

	//EGL_EXT_device_enumeration
	printf("EGL_EXT_device_enumeration\n");
	eglQueryDevicesEXT = (PFNEGLQUERYDEVICESEXTPROC)eglGetProcAddress("eglQueryDevicesEXT");
	printf("%p eglQueryDevicesEXT\n", eglQueryDevicesEXT);
	if (eglQueryDevicesEXT)
	{
		EGLint num = 0;
		EGLBoolean r = eglQueryDevicesEXT(0, nullptr, &num);
		printf("%d eglQueryDevicesEXT num %d\n", r, num);
		std::vector<EGLDeviceEXT> devices(num);
		r = eglQueryDevicesEXT(devices.size(), devices.data(), &num);
		printf("%d eglQueryDevicesEXT num %d\n", r, num);
		for (size_t i = 0; i < devices.size(); i++)
		{
			printf(" %zu: %p\n", i, devices[i]);
			if (eglQueryDeviceStringEXT)
			{
				printf("  EGL_EXTENSIONS: %s\n", eglQueryDeviceStringEXT(devices[i], EGL_EXTENSIONS));
				printf("  EGL_DRM_RENDER_NODE_FILE_EXT: %s\n", eglQueryDeviceStringEXT(devices[i], EGL_DRM_RENDER_NODE_FILE_EXT));
			}
			//EGL_EXT_platform_device
			if (have_EXT_platform_base)
			{
				//EGL_EXT_explicit_device
				EGLint attribs[3]{ EGL_DEVICE_EXT, (EGLint)devices[i], EGL_NONE };//32bit only
				if (have_MESA_platform_surfaceless)
				{
					printf("  platform_surfaceless wuth device %p\n", devices[i]);
					EGLDisplay dpy = eglGetPlatformDisplayEXT(EGL_PLATFORM_SURFACELESS_MESA, EGL_DEFAULT_DISPLAY, attribs);
					testEglDisplay(dpy);
				}

				attribs[0] = EGL_NONE;
				printf("  platform_device %p\n", devices[i]);
				EGLDisplay dpy = eglGetPlatformDisplayEXT(EGL_PLATFORM_DEVICE_EXT, devices[i], attribs);
				testEglDisplay(dpy);
			}
		}
	}

	EGLDisplay dpy = EGL_NO_DISPLAY;

	dpy = eglGetDisplay(EGL_DEFAULT_DISPLAY);
	printf("EGL_DEFAULT_DISPLAY\n");
	testEglDisplay(dpy);

	HINSTANCE inst = GetModuleHandle(nullptr);
	WNDCLASS wndClass{ CS_HREDRAW | CS_VREDRAW | CS_OWNDC,DefWindowProc,0,0,inst,0,0,0,0,TEXT("EGLWin") };
	RegisterClass(&wndClass);
	HWND window = CreateWindowEx(WS_EX_APPWINDOW, TEXT("EGLWin"), TEXT("EGL"), WS_OVERLAPPEDWINDOW,
		CW_USEDEFAULT, CW_USEDEFAULT, 640, 480, nullptr, nullptr, inst, nullptr);
	//ShowWindow(window, SW_SHOW);
	HDC dc = GetDC(window);

	dpy = eglGetDisplay(dc);
	printf("eglGetDisplay(HDC)\n");
	testEglDisplay(dpy);

	if (have_EXT_platform_base && have_MESA_platform_surfaceless)
	{
		EGLint attribs[3]{ EGL_NONE };

		printf("platform_surfaceless without device\n");
		dpy = eglGetPlatformDisplayEXT(EGL_PLATFORM_SURFACELESS_MESA, EGL_DEFAULT_DISPLAY, attribs);
		testEglDisplay(dpy);
	}

	return 0;
}

int main()
{
	if (loadEgl())
		return -1;

	if (initEgl())
	{
		unloadEgl();
		return -1;
	}

	//

	unloadEgl();

	return 0;
}
