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


///////////////////////////////////////////////////////////////////////////////////////////////////////

namespace vml
{

	namespace os
	{

		class Logger
		{
		
				private:

					std::vector<std::string>	  Strings;
					std::basic_stringstream<char> Stream;
					size_t						  StrSize;
					size_t						  ColumnsNumber;
					char						  *Str;
					size_t						  *Columns;
					size_t						  StrLength;
					std::string					  FileName;				// string holding log's filename
					unsigned int				  Flags;				// flags
					std::ofstream				  FileStream;			// file stream

					// -------------------------------------------------------------------
					// reserved bit flags

					const static unsigned int INITTED = vml::bits32::BIT0;

					// ------------------------------------------------------------------
					// truncate a string to lenght

					std::string Truncate(const std::string &text, const size_t l)
					{
						// constant 3 is related to the number of dots
						// replacing the truncate 'text' part

						if (l <= 3) return text;
						if (text.size() < 3) return text;
						if (text.size() > l)
							return text.substr(0, l - 3) + "...";
						return text;
					}

					// -----------------------------------------------------------------------------------

					std::string CurrentDate()
					{
						time_t l_ttime;
						tm l_curTime;
						errno_t err;
						time(&l_ttime);
						err = localtime_s(&l_curTime, &l_ttime);
						if (err)
							vml::os::Error("[ Logger ] : Cannot convert date string for file ' %s '",FileName.c_str());
						char l_cStart[128] = { 0 };
						strftime(l_cStart, 128, "%m/%d/%Y at %H:%M:%S", &l_curTime);
						std::string ts;
						ts.assign(l_cStart);
						return ts;
					}

				
				public:
				
					// --------------------------------------------------------------------
					// The base case: we just have a single element

					template <typename T>
					void Print(T t)
					{
						Stream.clear();
						Stream.str(std::string());
						Stream << t;
						Strings.emplace_back(Stream.str());
					}

					// --------------------------------------------------------------------
					// The recursive case: we take a number, alongside
					// some other numbers, and produce their sum.

					template <typename T, typename... Rest>
					void Print(T t, Rest... rest)
					{
						Stream.clear();
						Stream.str(std::string());
						Stream << t;
						Strings.emplace_back(Stream.str());
						Print(rest...);
					}

					// --------------------------------------------------------------------

					template <typename T, typename... Rest>
					void Out(T t, Rest... rest)
					{
						if (!vml::bits32::Get(Flags, INITTED))
							vml::os::Error("[ Logger ] : Logger not initialized ( call Init function )");

						Strings.clear();

						memset(Str, 0, sizeof(char) * StrLength);

						// recursively obtain strings 

						Print(t, rest...);

						// see if strings needs truncations
						// last does not need truncation

						for (size_t i = 0; i < Strings.size(); ++i)
							Strings[i] = Truncate(Strings[i], Columns[i + 1]);

						// sets initial distance from origin

						StrLength = 0;

						for (size_t i = 0; i < Columns[0]; ++i) Str[StrLength++] = ' ';

						for (size_t j = 0; j < Strings.size(); ++j)
						{
							size_t n = Strings[j].size();

							for (size_t i = 0; i < n; ++i)
							{
								Str[StrLength++] = Strings[j][i];
							}

							if (j != Strings.size() - 1)
							{
								for (size_t i = 0; i < Columns[j + 1] - n; ++i)
								{
									Str[StrLength++] = ' ';
								}
							}

						}

						Str[StrLength] = 0;

						// writes output on file stream

						if (!FileStream.is_open())
							vml::os::Error("[ Logger ] : Stream not open for writing\n(%s)", Str);
						else
							FileStream << Str << std::endl;
					}

					// ---------------------------------------------

					void SetColumnWidth(size_t i, size_t value)
					{
						if (value < 4) return;
						Columns[i] = value;
					}

					void SetColumnWidth(size_t value)
					{
						if (value < 4) return;
						for (size_t i = 0; i < ColumnsNumber; ++i) Columns[i] = value;
					}

					// ---------------------------------------------

					bool IsInitted() const
					{
						return vml::bits32::Get(Flags, INITTED);
					}

					unsigned int GetFlags() const
					{
						return Flags;
					}

					const std::string &GetFileName() const
					{
						return FileName;
					}

					size_t GetColumnWidth(size_t i)
					{
						if (i <= 0 || i >= ColumnsNumber)return 0;
						return Columns[i];
					}
					
					// ------------------------------------------------------------
					// initialise debug logger

					void Init(const std::string &filename)
					{
						
						if (filename.empty())
							vml::os::Error("[ Logger ] : FileName is empty");
						Flags = 0;
						FileName = filename;
						FileStream.open(FileName, std::ofstream::out);
						if (!FileStream.is_open())
							vml::os::Error("[ Logger ] : Cannot open file ' %s '",FileName.c_str());
						FileStream.close();
						vml::bits32::SetToTrue(Flags, INITTED);
						FileStream.open(FileName.c_str(), std::ios::out | std::ios::app);
						if (!FileStream.is_open())
							vml::os::Error("[ Logger ] : Cannot open file %s", FileName.c_str());
					
					}

					// ------------------------------------------------------------
					// load a text file

					std::string Load()
					{
						std::ifstream in(FileName.c_str(), std::ifstream::in);
						if (!in.is_open())
							vml::os::Error("[ Logger ] : Cannot open file %s", FileName.c_str());
						std::string str;
						str.assign((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
						in.close();
						return str;
					}

					// ------------------------------------------------------------
					// closes stream

					void Close()
					{
						FileStream.close();
					}
				
					// ---------------------------------------------
					// ctor / dtor

					Logger()
					{
						// sets stream precision to 4 decimals

						Stream.precision(4);

						// allocate memory and initialise data

						ColumnsNumber = 64;							// 64 columns should be enough for everyone
						Columns = new size_t[ColumnsNumber];
						StrSize = 8192;								// a single line of 8192 chars should be enough for everyone
						Str = new char[StrSize];
						memset(Str, 0, sizeof(char) * StrSize);

						// this will clear the str array the first 
						// time the out function is called

						StrLength = StrSize;

						// all columns have a 32 space width
						// except the first one which , by default is set at 0

						Columns[0] = 0;
						for (size_t i = 1; i < ColumnsNumber; i++)
							Columns[i] = 32;

						// inits flags

						FileName = "";
						Flags = 0;
					}

					~Logger()
					{
						if ( Str) delete Str;
						if ( Columns ) delete Columns;
						if ( FileStream.is_open() )
							FileStream.close();
					}

		};
	
	} // end of os namespace

} // end of vml namespace

