#pragma once

////////////////////////////////////////////////////////////////////////////////////
//	This source file is part of v71's engine
//
//	Copyright (c) 2011-2016 v71 
//
//	Permission is hereby granted, free of charge, to any person obtaining a copy
//	of this software and associated documentation files (the "Software"), to deal
//	in the Software without restriction, including without limitation the rights
//	to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
//	copies of the Software, and to permit persons to whom the Software is
//	furnished to do so, subject to the following conditions:
//
//	The above copyright notice and this permission notice shall be included in
//	all copies or substantial portions of the Software.
//
//	THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
//	IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
//	FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
//	AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
//	LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
//	OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
//	THE SOFTWARE.

//////////////////////////////////////////////////////////////////////////////////////////////
// OpenGL and GLEW Header Files and Libraries


#include <GL\glew.h>
#include <GL\wglew.h>
#pragma comment(lib, "glew32.lib")
#include <GLFW\glfw3.h>
#define GLFW_EXPOSE_NATIVE_WGL
#define GLFW_EXPOSE_NATIVE_WIN32
#include <GLFW\glfw3native.h>

//////////////////////////////////////////////////////////////////////////////////////////////////

#include <vml\engine.h>

namespace vml
{

	class GLApplication
	{
		protected:

			//------------------------------------------------------------------------------
			// private data

			unsigned int	Flags;
			GLFWwindow*		Window;
			bool			Running;
			std::string		RendererString;
			std::string		VersionString;
			unsigned int	GlFallBackVersion;
			int				ScreenWidth;
			int				ScreenHeight;
			double			MouseX;
			double			MouseY;
			double			MouseXDelta;
			double			MouseYDelta;
			int				LeftButtonState;
			int				RightButtonState;
//			GLfloat			CurrentTime;
//			GLfloat			DeltaTime;					// Time between current frame and last frame
//			GLfloat		    LastTime;  					// Time of last frame


			// ---------------------------------------------------------------------------
			// gets opengl fall back string

			bool ExtractFallBackString(unsigned int flags)
			{
				if (vml::bits32::Get(flags, OPENGL_3_3)) { vml::bits32::SetToTrue(Flags, OPENGL_3_3); GlFallBackVersion = OPENGL_3_3; return true; }
				if (vml::bits32::Get(flags, OPENGL_4_0)) { vml::bits32::SetToTrue(Flags, OPENGL_4_0); GlFallBackVersion = OPENGL_4_0; return true; }
			//	if (vml::bits32::Get(flags, OPENGL_4_1)) { vml::bits32::SetToTrue(Flags, OPENGL_4_1); GlFallBackVersion = OPENGL_4_1; return true; }
			//	if (vml::bits32::Get(flags, OPENGL_4_2)) { vml::bits32::SetToTrue(Flags, OPENGL_4_2); GlFallBackVersion = OPENGL_4_2; return true; }
			//	if (vml::bits32::Get(flags, OPENGL_4_3)) { vml::bits32::SetToTrue(Flags, OPENGL_4_3); GlFallBackVersion = OPENGL_4_3; return true; }
			//	if (vml::bits32::Get(flags, OPENGL_4_4)) { vml::bits32::SetToTrue(Flags, OPENGL_4_4); GlFallBackVersion = OPENGL_4_4; return true; }
			//	if (vml::bits32::Get(flags, OPENGL_4_5)) { vml::bits32::SetToTrue(Flags, OPENGL_4_5); GlFallBackVersion = OPENGL_4_5; return true; }
			//	if (vml::bits32::Get(flags, OPENGL_4_6)) { vml::bits32::SetToTrue(Flags, OPENGL_4_6); GlFallBackVersion = OPENGL_4_6; return true; }
				return false;
			}

			// ---------------------------------------------------------------------------
			// checks opengl errors

			void CheckGLError(const std::string &tag)
			{
				GLenum err = glGetError();
				
				std::string text;

				switch (err)
				{
					case GL_NO_ERROR:																						break;
					case GL_INVALID_ENUM:					text = tag + " : GL error GL_INVALID_ENUM";						break;
					case GL_INVALID_VALUE:					text = tag + " : GL error GL_INVALID_VALUE ";					break;
					case GL_INVALID_OPERATION:				text = tag + " : GL error GL_INVALID_OPERATION";				break;
					case GL_INVALID_FRAMEBUFFER_OPERATION:	text = tag + " : GL error GL_INVALID_FRAMEBUFFER_OPERATION";	break;
					case GL_OUT_OF_MEMORY:					text = tag + " : GL error GL_OUT_OF_MEMORY";					break;
					case GL_STACK_OVERFLOW:					text = tag + " : GL_error GL_STACK_OVERFLOW";					break;
					case GL_STACK_UNDERFLOW:				text = tag + " : GL_error GL_STACK_UNDERFLOW";					break;
				
				}

				vml::os::Error("%s", vml::strings::StringConverter::FromStringToWString(text).c_str());
			}
			
		public:

			// ---------------------------------------------------------------------------
			// preferences flags

			static const unsigned int	WINDOWED   = vml::bits32::BIT0;
			static const unsigned int	FULLSCREEN = vml::bits32::BIT1;
			static const unsigned int	HIDECURSOR = vml::bits32::BIT2;
			static const unsigned int	MAXIMIZED  = vml::bits32::BIT3;
			static const unsigned int	LOCKSWAP   = vml::bits32::BIT4;

			// ---------------------------------------------------------------------------
			// opengl preferences flags

			static const unsigned int	OPENGL_3_3 = vml::bits32::BIT10;
			static const unsigned int	OPENGL_4_0 = vml::bits32::BIT11;
			static const unsigned int	OPENGL_4_1 = vml::bits32::BIT12;
			static const unsigned int	OPENGL_4_2 = vml::bits32::BIT13;
			static const unsigned int	OPENGL_4_3 = vml::bits32::BIT14;
			static const unsigned int	OPENGL_4_4 = vml::bits32::BIT15;
			static const unsigned int	OPENGL_4_5 = vml::bits32::BIT16;
			static const unsigned int	OPENGL_4_6 = vml::bits32::BIT17;

			// ---------------------------------------------------------------------------
			// This initializes our window and creates the OpenGL context

			bool Init(int width, int height, const std::string &strTitle, unsigned int flags)
			{
				// get flags

				Flags = flags;

				// sts window's dimensions

				ScreenWidth = width;
				ScreenHeight = height;

				// This tries to first init the GLFW library and make sure it is available

				if (!glfwInit())
				{
					glfwTerminate();
					vml::os::Error("cannot init glfw library");
				}
			
				// gets fallback string for opengl versioning
				/*
				if ( !ExtractFallBackString(Flags))
				{
					glfwTerminate();
					vml::os::Error("gl fallback version error");
				}
								
				if (GlFallBackVersion == OPENGL_3_3)
				{
					// Set our OpenGL version to 3.3 using the core profile

					glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
					glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
					glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
					glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
				}
				*/
			//	if (GlFallBackVersion == OPENGL_4_0)
				{
					// This tells OpenGL that we want a multi-sampling value of 4 (anti-aliasing)

					//glfwWindowHint(GLFW_SAMPLES, 4);

					// Set our OpenGL version to 4 using the core profile

					glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
					glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);
					glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
					glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
					glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_FALSE);
				}
				
		//		vml::os::Message::Trace(L"Opengl version supported : %s\n", vml::strings::StringConverter::FromStringToWString(GetGlFallBackVersionString()).c_str());
	
				// check if window is at fullscreen or not

				bool windowed = vml::bits32::Get(Flags, WINDOWED);
				bool fullscreen = vml::bits32::Get(Flags, FULLSCREEN);

				if ((windowed && fullscreen) || (!windowed && !fullscreen))
				{
					glfwTerminate();
					vml::os::Error("couldn't set up screen mode choose fullscreen or windowed");
				}

				// Create a window either in full screen 

				if (fullscreen && !windowed)
				{
					const GLFWvidmode *mode = glfwGetVideoMode( glfwGetPrimaryMonitor());

					glfwWindowHint(GLFW_RED_BITS, mode->redBits);
					glfwWindowHint(GLFW_GREEN_BITS, mode->greenBits);
					glfwWindowHint(GLFW_BLUE_BITS, mode->blueBits);
					glfwWindowHint(GLFW_REFRESH_RATE, mode->refreshRate);

					Window  = glfwCreateWindow(mode->width, mode->height, strTitle.c_str(),  glfwGetPrimaryMonitor(), nullptr);

					// exit with error if context cannot be created

					if (!Window)
					{
						glfwTerminate();
						vml::os::Error("Can't init glfw window context");
					}
				}

				// create a windowed window

				if (windowed && !fullscreen)
				{
					Window = glfwCreateWindow(ScreenWidth, ScreenHeight, strTitle.c_str(), nullptr, nullptr);

					// exit with error if context cannot be created

					if (!Window)
					{
						glfwTerminate();
						vml::os::Error("Can't init glfw window context");
					}
					
					// windows specific
					// window is maximized only if mode is windowed

					if (vml::bits32::Get(Flags, MAXIMIZED))
						ShowWindow(glfwGetWin32Window(Window), SW_SHOWMAXIMIZED);

					// gets new window extents

					glfwGetFramebufferSize(Window, &ScreenWidth, &ScreenHeight);
				}

				// Create the OpenGL context from the window and settings specified

				glfwMakeContextCurrent(Window);

				// get version info

				RendererString =std::string(reinterpret_cast<const char*>(glGetString(GL_RENDERER)));
				VersionString  =std::string(reinterpret_cast<const char*>(glGetString(GL_VERSION)));

				// This turns off the vertical sync to your monitor so it renders as fast as possible

				bool lockswap = vml::bits32::Get(Flags, LOCKSWAP);

				if ( lockswap )
					glfwSwapInterval(1);
				else
					glfwSwapInterval(0);

				// This turns on STICKY_KEYS for keyboard input

				glfwSetInputMode(Window, GLFW_STICKY_KEYS, GL_TRUE);
				glfwSetInputMode(Window, GLFW_STICKY_MOUSE_BUTTONS, 1);

				// We want to hide the mouse since it will be used to move the camera's view around
				// and don't want to see it being pushed up into the top left corner.

				if (vml::bits32::Get(Flags, HIDECURSOR))
					glfwSetInputMode(Window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

				// Initialize the GLEW library and attach all the OpenGL functions and extensions
				// Tell GLEW to grab all the OpenGL functions and extensions even if "experimental"

				glewExperimental = GL_TRUE;

				GLenum err = glewInit();

				// If we had an error, return -1.  Be sure to see if glewExperimental isn't true, this worked for me.

				if (err!=GLEW_OK)
				{
					glfwTerminate();
					vml::os::Error("Failed to initialize glew");	
				}

				return true;
			}

			// ---------------------------------------------------------------------------
			// This function processes all the application's input 
			// and returns a bool to tell us if we should continue

			void InitEvents()
			{
				// Use the GLFW function to check for the user pressing the Escape button, as well as a window close event.

				if (glfwGetKey(Window, GLFW_KEY_ESCAPE) == GLFW_PRESS || glfwWindowShouldClose(Window) != 0)
					Running = false;
			
				// detect if window resizes and changes screen dimensions accordingly

				glfwGetFramebufferSize(Window, &ScreenWidth, &ScreenHeight);

				// Grab the current mouse position from our window

				glfwGetCursorPos(Window, &MouseX, &MouseY);

				// compute mouse deltas

				MouseXDelta -= MouseX;
				MouseYDelta -= MouseY;

				LeftButtonState = glfwGetMouseButton(Window, GLFW_MOUSE_BUTTON_1);
				RightButtonState = glfwGetMouseButton(Window, GLFW_MOUSE_BUTTON_2);

			}

			// ---------------------------------------------------------------------------

			void SetWindowTitle(const std::string &str)
			{
				glfwSetWindowTitle(Window,str.c_str());
			}

			// ---------------------------------------------------------------------------

			void SwapBuffers()
			{
				glfwSwapBuffers(Window);
			}
			
			// ---------------------------------------------------------------------------

			void PollEvents()
			{
				// reset mouse deltas for the next cycle

				MouseXDelta = MouseX;
				MouseYDelta = MouseY;

				// Poll the input events to see if the user quit or closed the window

				glfwPollEvents();
			}

			// ---------------------------------------------------------------------------
			// checks opengl errors

			const std::string GetGlFallBackVersionString()
			{
				switch (GlFallBackVersion)
				{
					case OPENGL_3_3: return "version33"; break;
					case OPENGL_4_0: return "version40"; break;
					case OPENGL_4_1: return "version41"; break;
					case OPENGL_4_2: return "version42"; break;
					case OPENGL_4_3: return "version43"; break;
					case OPENGL_4_4: return "version44"; break;
					case OPENGL_4_5: return "version45"; break;
					case OPENGL_4_6: return "version46"; break;
				}

				// we never get here

				return "No versioning";
			}
		
			//------------------------------------------------------------------------------
			// getters
 
			bool		       IsFullscreen()		 const { return vml::bits32::Get(Flags, FULLSCREEN); }
			bool		       IsWindowed()			 const { return vml::bits32::Get(Flags, WINDOWED); }
			bool	   	       IsMaxmized()			 const { return vml::bits32::Get(Flags, MAXIMIZED); }
			bool		       IsMouseVisible()		 const { return vml::bits32::Get(Flags, HIDECURSOR); }
			unsigned int       GetFlags()			 const { return Flags; }
			int			       GetScreenWidth()		 const { return ScreenWidth; }
			int			       GetScreenHeight()	 const { return ScreenHeight; }
			double		       GetMouseX()			 const { return MouseX; }
			double		       GetMouseY()			 const { return MouseY; }
			double		       GetMouseXDelta()      const { return MouseXDelta; };
			double		       GetMouseYDelta()      const { return MouseYDelta; }
			int			       GetLeftButtonState()  const { return LeftButtonState; }
			int			       GetRightButtonState() const { return RightButtonState;}
			bool		       IsRunning()		     const { return Running; }
			GLFWwindow		  *GetWindow()           const { return Window; }
			const std::string &GetRenderString()     const { return RendererString; }
			const std::string &GetVersionString()    const { return VersionString; }
			int				   GetFallBackVersion()  const { return GlFallBackVersion; }

			//------------------------------------------------------------------------------
			// shut system up

			bool Close()
			{
				// closes window and opengl contex
				
				glfwDestroyWindow(Window);
				glfwTerminate();

				return true;
			}

			////////////////////////////////////////////////////////////////////////
			// ctor / dtor

			GLApplication()
			{
				Window			    = nullptr;
				ScreenWidth		    = 0;
				ScreenHeight	    = 0;
				RightButtonState    = 0;
				LeftButtonState     = 0;
				Flags			    = 0;
				MouseX		 	    = 0;
				MouseY			    = 0;
				MouseXDelta		    = 0;
				MouseYDelta		    = 0;
				Running			    = true;
				GlFallBackVersion   = OPENGL_4_0;
			}

			~GLApplication()
			{
			}

	};

} // end of vml namespace
