#pragma once

////////////////////////////////////////////////////////////////////////////////////
//	This source file is part of v71's engine
//
//	Copyright (c) 2011-2020 v71 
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

namespace vml
{

	namespace os
	{

		////////////////////////////////////////////////////////
		// class for handling paths

		class Paths
		{

			private:

				// paths

				std::string	MainDrive;
				std::string	MainPath;
				std::unordered_map< std::string, std::string > Dirs;

			public:

				// -------------------------------------------------------------------------------------------
				// getters

				const std::string &GetMainDrive() const { return MainDrive; }
				const std::string &GetMainPath() const { return MainPath; }

				// -----------------------------------------------------
				// gets path dir given a name

				const std::string GetDir(const std::string &dir) const
				{
					if (dir.empty()) vml::os::Error("Empty string for dir");
					std::string path = vml::strings::StringUtils::TrimAndLower(dir);
					auto found = Dirs.find(path);
					if (found == Dirs.end())
						vml::os::Error("Path ' %s ' not present", dir.c_str());
					return MainDrive + MainPath + (*found).second;
				}

				// ------------------------------------------------------------------------------
				// setters

				void SetMainDrive(const std::string &drive)
				{
					if (drive.empty()) vml::os::Error("Empty string for drive");
					MainDrive = vml::strings::StringUtils::TrimAndLower(drive);
				}

				// ---------------------------------------------------------------------------------------

				void SetMainPath(const std::string &path)
				{
					if (path.empty()) vml::os::Error("Empty string for path");
					MainPath = vml::strings::StringUtils::TrimAndLower(path);
				}

				// ---------------------------------------------------------------------------------------

				void AddDir(const std::string &dir)
				{
					if (dir.empty()) vml::os::Error("Empty string for dir");
					std::string path = vml::strings::StringUtils::TrimAndLower(dir);
					auto found = Dirs.find(path);
					if (found != Dirs.end())
						vml::os::Error("Path ' %s ' already present",dir.c_str());
					Dirs.insert(std::pair<std::string, std::string>(path, path));
				}

			
				// -------------------------------------------------------------------------------------------

				void RemoveDir(const std::string &dir)
				{
					if (dir.empty()) vml::os::Error("Empty string for dir");
					std::string path = vml::strings::StringUtils::TrimAndLower(dir);
					auto found = Dirs.find(path);
					if (found == Dirs.end())
						vml::os::Error("Path ' %s ' not present", dir.c_str());
					Dirs.erase(found);
				}

				// -------------------------------------------------------------------------------------------

				std::string DumpPaths()
				{
					std::string text;
					for ( auto it = Dirs.begin(); it != Dirs.end(); ++it)
						text += MainDrive + MainPath + (*it).second + "\n";
					return text;
				}

				// -------------------------------------------------------------------------------------------
				// ctor / dtor

				Paths() {}
				~Paths() {}

			};
	
	} // end of utils namespace

} // end of vml namespace
