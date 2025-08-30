#pragma once


namespace vml
{

	namespace os
	{

		class CFileUtils
		{
			private:

				// -------------------------------------------------

				const bool IsSeparator(char p)
				{
					return p == '/' || p == '\\';
				}

				// -------------------------------------------------

				const std::string StripSeparator(std::string s)
				{
					while (!s.empty() && IsSeparator(s.back()))
						s.pop_back();
					return std::move(s);
				}

				// -------------------------------------------------

				const std::string StripParent(std::string s)
				{
					if (IsRootDirectory(s))
						return std::string();

					s = StripSeparator(s);

					// ShlWapi functions do not play well with forward slashes.
					// Do not replace this with PathStripPath!

					std::string::size_type pos = FindFilenamePos(s);
					if (pos == std::string::npos)
						return std::string();
					s.erase(0, pos);
					return std::move(s);
				}

				// -------------------------------------------------

				const std::string AddSeparator(std::string s)
				{
					if (s.empty() || IsSeparator(s.back()))
						return std::move(s);
					s += '/';
					return std::move(s);
				}

				// -------------------------------------------------

				const std::string StripExt(std::string s)
				{
					std::string::size_type extPos = FindExtensionPos(s);
					if (extPos != std::string::npos)
						s.erase(extPos - 1);
					return std::move(s);
				}

				// -------------------------------------------------

				const std::string::size_type FindExtensionPos(const std::string &s)
				{
					// ShlWapi functions do not play well with forward slashes.
					// Do not replace this with PathFindExtension on Windows!

					if (s.back() == '.')
						return std::string::npos;

					std::string::size_type start = FindFilenamePos(s);
					if (start == std::string::npos)
						return std::string::npos;

					std::string::size_type n = s.find_last_of('.');
					if (n == std::string::npos || n < start)
						return std::string::npos;

					return n + 1;
				}
				
			public:

				// -------------------------------------------------

				const bool FileExists(const std::string &path)
				{
					return GetFileAttributes( vml::strings::convert::ToWString(path).c_str()) != INVALID_FILE_ATTRIBUTES;
				}

				// -------------------------------------------------

				const bool IsRelativePath(const std::string &path)
				{

					if (path.empty())
						return true;

					if (IsSeparator(path[0]))
						return false;

					// ShlWapi functions do not play well with forward slashes.
					// Do not replace this with PathIsRelative!

					if (path.size() >= 2)
					{
						// UNC path (e.g. \\foo\bar.txt)

						if (IsSeparator(path[0]) && IsSeparator(path[1]))
							return false;

						// We're ignoring drive relative paths (e.g. C:foo.txt) here,
						// since not even the WinAPI gets them right.

						if (path[1] == ':')
							return false;
					}

					return true;
				}

				// -------------------------------------------------

				const bool IsRootDirectory(const std::string &s)
				{
					if (s.size() == 1 && IsSeparator(s[0]))
						return true;

					// Fully qualified drive paths (e.g. C:\)

					if (s.size() == 2 && s[1] == ':')
						return true;

					if (s.size() == 3 && s[1] == ':' && IsSeparator(s[2]))
						return true;

					// UNC style path (e.g. network drives)

					if (s.size() == 2 && IsSeparator(s[0]) && IsSeparator(s[1]))
						return true;

					return false;
				}

				// -------------------------------------------------

				const std::string::size_type FindFilenamePos(const std::string &s)
				{
					if (s.empty() || IsSeparator(s.back()))
						return std::string::npos;

					if (s.back() == ':')
						return std::string::npos;

					// find separator position

					std::string::size_type n = s.find_last_of("/\\");

					if (n == std::string::npos)
						n = s.find_last_of(':');

					if (n == std::string::npos)
						return 0;
					else
						return n + 1;
				}

				// -------------------------------------------------

				std::string ExtractParent(std::string s)
				{
					if (IsRootDirectory(s))
						return std::move(s);

					s = StripSeparator(s);

					// ShlWapi functions do not play well with forward slashes.
					// Do not replace this with PathRemoveFileSpec!

					std::string::size_type pos = FindFilenamePos(s);

					if (pos == std::string::npos)
						return std::move(s);

					s.erase(pos);

					if (!IsRootDirectory(s))
						s = StripSeparator(std::move(s));

					return std::move(s);

				}

				// -------------------------------------------------

				const std::string ExtractBase(std::string s)
				{
					return StripExt(StripParent(std::move(s)));
				}

				// -------------------------------------------------

				const std::string ExtractExt(std::string s)
				{
					std::string::size_type extPos = FindExtensionPos(s);
					if (extPos != std::string::npos)
						return s.substr(extPos);
					else
						return std::string();
				}

				// -------------------------------------------------

				bool CheckExtension(const std::string &path, const std::string &ext)
				{
					std::string pathExt = ExtractExt(path);

					if (pathExt.size() != ext.size())
						return false;

					// Sinze extensions don't normally contain localized characters, this should work fine

					for (size_t i = 0; i < pathExt.size(); ++i)
						if (toupper(pathExt[i]) != toupper(ext[i]))
							return false;

					return true;
				}

				// -------------------------------------------------

				const bool FileCopy(const std::string &src, const std::string &dst, bool createDstDir)
				{
					if (createDstDir)
					{
						std::string parent(ExtractParent(dst));
						if (!parent.empty() && !CreateDir(parent))
							return false;
					}
					return CopyFile(vml::strings::convert::ToWString(src).c_str(), 
									vml::strings::convert::ToWString(dst).c_str(), false) != 0;
				}

				// -------------------------------------------------

				const bool ChangeCurrentDir(const std::string &dir)
				{
					return SetCurrentDirectoryA(dir.c_str()) != 0;
				}

				// -------------------------------------------------

				const bool CreateDir(const std::string &path, bool recursive = true)
				{
					std::string p(StripSeparator(path));

					if (FileExists(p))
					{
						return true;
					}
					else
					{
						std::string parent = ExtractParent(p);

						if (!parent.empty() && !FileExists(parent) && (!recursive || !CreateDir(parent)))
							return false;

						return CreateDirectory(vml::strings::convert::ToWString(p).c_str(), nullptr) != 0;
					}
				}

				// -------------------------------------------------
				
				const std::string GetCurrentDir()
				{
					char working_directory[MAX_PATH + 1];
					GetCurrentDirectoryA(sizeof(working_directory), working_directory); // **** win32 specific ****
					return std::string(working_directory);
				}
				
				// -------------------------------------------------

				const std::string ToAbsolutePath(const std::string &path)
				{
					char tmpBuffer[2048];

					DWORD size = GetFullPathNameA(path.c_str(), sizeof(tmpBuffer), tmpBuffer, nullptr);

					if (size >= sizeof(tmpBuffer))
					{
						char tmpBuf[2048] = { 0 };

						size = GetFullPathNameA(path.c_str(), size + 1, tmpBuf, nullptr);
						if (size)
							return std::string(tmpBuf, size);
					}
					else if (size != 0)
					{
						return std::string(tmpBuffer, size);
					}

					// Native APIs failed us, so let's do the naive solution

					if (IsRelativePath(path))
						return GetCurrentDir() + path;

					return path;
				}

				// -------------------------------------------------

				const std::string GetExecutablePath()
				{
					char tmpBuffer[2048];

					DWORD size = GetModuleFileNameA(nullptr, tmpBuffer, sizeof(tmpBuffer));

					if (size >= sizeof(tmpBuffer))
					{
						char tmpBuf[2048] = { 0 };

						size = GetModuleFileNameA(nullptr, tmpBuf, size + 1);

						if (size)
							return std::string(tmpBuf, size);
					}

					else if (size != 0)
					{
						return std::string(tmpBuffer, size);
					}
					return std::string();
				}

				// -------------------------------------------------
				// ctor / dtor

				CFileUtils()
				{
				}

				~CFileUtils()
				{
				}

			};


	}   // namespace os

}   // namespace vml
