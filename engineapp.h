#pragma once

class CEngineApp
{
		private:

			// -----------------------------------------------------------
			//

			GLFWwindow* Window;

		public:

			// -----------------------------------------------------------
			//

			bool InitMain(unsigned int flags)
			{
				return vml::Main.Init(vml::Main.VERBOSE);
			}

			// -----------------------------------------------------------
			//

			bool CloseMain()
			{
				return vml::Main.Close();
			}

			// -----------------------------------------------------------
			//

			bool InitGlWindow(int width, int height, const std::string &title, unsigned int flags)
			{
				bool ret=vml::GlWindow.Init(width, height, title, flags);
				Window = const_cast<GLFWwindow*>(vml::GlWindow.GetWindow());
				return ret;
			}

			// -----------------------------------------------------------
			//

			GLFWwindow *GetGlWindow()
			{
				return Window;
			}

			// -----------------------------------------------------------
			//

			bool CloseGlWindow()
			{
				return vml::GlWindow.Close();
			}

			// -----------------------------------------------------------
			//
			
			__forceinline void InitEvents()
			{
				vml::GlWindow.InitEvents();
			}
		
			// -----------------------------------------------------------
			//

			__forceinline bool  IsWindowRunning() const 
			{
				return vml::GlWindow.IsRunning();
			}

			// -----------------------------------------------------------
			//

			__forceinline void SetWindowTitle(const std::string &str)
			{
				vml::GlWindow.SetWindowTitle(str);
			}

			// -----------------------------------------------------------
			//

			__forceinline void SwapBuffers()
			{
				vml::GlWindow.SwapBuffers();
			}

			// -----------------------------------------------------------
			//

			__forceinline void PollEvents()
			{
				vml::GlWindow.PollEvents();
			}

			// -----------------------------------------------------------
			//

			virtual bool LoadResources() = 0;
			virtual void DisposeResources() = 0;

			// -----------------------------------------------------------
			// ctor / dtor

			CEngineApp()
			{
				Window = nullptr;
			}

			virtual ~CEngineApp()
			{}

};
