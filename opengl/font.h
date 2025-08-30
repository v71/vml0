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

#include <ft2build.h>
#include FT_FREETYPE_H  

///////////////////////////////////////////////////////////////////////////
// class for font rendering trhough atlas font texture

namespace vml
{
	namespace fonts
	{
		/////////////////////////////////////////////////////////
		// font argument class

		class GlFontArgs
		{
			private:

				int Size;

			public:

				int GetSize() const { return Size; }

				// -----------------------------------------------------------------------
				// ctor / dtor

				GlFontArgs(int size)
				{
					if (size <= 0)
						vml::os::Error("Font Size must be > 0");
					Size = size;
				}

				~GlFontArgs()
				{}
		};

		//////////////////////////////////////////////////////////////////
		// font class

		class GlFont : public vml::Asset
		{
			private:

				// -----------------------------------------------------------------------------

				struct Character
				{
					float advanceX;
					float advanceY;
					float bitmapWidth;
					float bitmapHeight;
					float bitmapLeft;
					float bitmapTop;
					float xOffset;
				};

				// -----------------------------------------------------------------------------

				GLuint								TexId;
				int									Width;					// width of texture
				int									Height;					// height of texture
				int									MaxHeight;
				bool								Initted;
				int									PixelSize;
				Character							Chars[128];
				FT_Face								Face;
				FT_GlyphSlot						Slot;
				GLuint								VAOid;					// vertex array object id
				GLuint								VertexBufferObject;		// vertex buffer object
				GLuint								IndexBufferObject;		// surface index buffer object
				std::vector<vml::meshes::Vertex3d>	VertexArray;			// array of vertices
				std::vector<unsigned int>			SurfaceIndices;			// vbo surface indices 	
				glm::mat4							MVP;
				vml::shaders::GlShaderProgram	   *FontShader;
				GLuint								ModelViewProjectionMatrixLocation;
				GLuint								TextureColorLocation;
				GLuint								TextureSamplerLocation;
				GLuint								ShaderProgram;

				// ---------------------------------------------------------------
				// compute text lenght in pixels

				int CalcWidth(const std::string &text)
				{
					int width = 0;
					for (size_t i = 0; i < text.size(); ++i)
						width += Chars[text[i]].advanceX;
					return width;
				}

			public:

				// ---------------------------------------------------------------
				// getters

				const GLuint GetTexID() const { return TexId; }
				const int GetAtlasWidth() const { return Width; }
				const int GetAtlasHeight() const { return Height; }
				const Character* GetCharInfo() const { return Chars; }
				const bool IsInitted() const { return Initted; }
				const int GetPixelSize() const { return PixelSize; }

				// ---------------------------------------------------------------

				void Draw(const std::string &text, const glm::vec2 &p0, const glm::vec4 &color, vml::views::View *view)
				{
					if (view == nullptr)
						vml::os::Error("GlFont : Null view matrix for textured quad font rendering");

					if (!Initted)
						vml::os::Error("GlFont : Ilb is not initialized");

					vml::meshes::Vertex3d NewVertex;
				
					float x, y;
					float ox, oy;
					float x2, y2;
					float w, h;
					FT_Vector kerning;
					Character *ch;
					size_t i;

					x = p0.x;
					y = p0.y - (float)view->GetViewPortHeight();
					y += Face->size->metrics.height >> 6;

					x = -1 + x;
					y = 1 - y;

					VertexArray.clear();
					SurfaceIndices.clear();

					i = 0;

					ox = x;
					oy = y;

					for (const char *p = text.c_str(); *p; ++p)
					{
						ch = &Chars[*p];

						if ((*p) == '\n')
						{
							x = ox;
							y -= MaxHeight;
						}

						x2 = x + ch->bitmapLeft;
						y2 = -y - ch->bitmapTop;
						w = ch->bitmapWidth;
						h = ch->bitmapHeight;

						if (*(p + 1))
						{
							// Calculate kerning value

							FT_Get_Kerning(Face,			        // font face handle
											*p,						// left glyph
											*(p + 1),				// right glyph
											FT_KERNING_DEFAULT,		// kerning mode
											&kerning);				// variable to store kerning value

							// Advance cursor to start of next character

							x += ch->advanceX + (kerning.x >> 6);
							y += ch->advanceY;
						}

						// Skip glyphs with no pixels (e.g. spaces)

						if (!w || !h)
							continue;

						// vertices

						NewVertex.Pos[0]    =  x2;
						NewVertex.Pos[1]    = -y2;
						NewVertex.Pos[2]    =  0;
						NewVertex.Pos[3]    =  1;
						NewVertex.Normal[0] =  0;
						NewVertex.Normal[1] =  0;
						NewVertex.Normal[2] =  0;
						NewVertex.UV[0]     =  ch->xOffset;
						NewVertex.UV[1]     =  0;
						NewVertex.Color[0]  =  1;
						NewVertex.Color[1]  =  1;
						NewVertex.Color[2]  =  1;
						NewVertex.Color[3]  =  1;

						VertexArray.emplace_back(NewVertex);

						NewVertex.Pos[0]    =  x2 + w;
						NewVertex.Pos[1]    = -y2;
						NewVertex.Pos[2]    =  0;
						NewVertex.Pos[3]    =  1;
						NewVertex.Normal[0] =  0;
						NewVertex.Normal[1] =  0;
						NewVertex.Normal[2] =  0;
						NewVertex.UV[0]     =  ch->xOffset + ch->bitmapWidth / Width;
						NewVertex.UV[1]     =  0;
						NewVertex.Color[0]  =  1;
						NewVertex.Color[1]  =  1;
						NewVertex.Color[2]  =  1;
						NewVertex.Color[3]  =  1;

						VertexArray.emplace_back(NewVertex);

						NewVertex.Pos[0]    =  x2 + w;
						NewVertex.Pos[1]    = -y2 - h;
						NewVertex.Pos[2]    =  0;
						NewVertex.Pos[3]    =  1;
						NewVertex.Normal[0] =  0;
						NewVertex.Normal[1] =  0;
						NewVertex.Normal[2] =  0;
						NewVertex.UV[0]     =  ch->xOffset + ch->bitmapWidth / Width;
						NewVertex.UV[1]     =  ch->bitmapHeight / Height;
						NewVertex.Color[0]  =  1;
						NewVertex.Color[1]  =  1;
						NewVertex.Color[2]  =  1;
						NewVertex.Color[3]  =  1;

						VertexArray.emplace_back(NewVertex);

						NewVertex.Pos[0]    =  x2;
						NewVertex.Pos[1]    = -y2 - h;
						NewVertex.Pos[2]    =  0;
						NewVertex.Pos[3]    =  1;
						NewVertex.Normal[0] =  0;
						NewVertex.Normal[1] =  0;
						NewVertex.Normal[2] =  0;
						NewVertex.UV[0]     =  ch->xOffset;
						NewVertex.UV[1]     =  ch->bitmapHeight / Height;
						NewVertex.Color[0]  =  1;
						NewVertex.Color[1]  =  1;
						NewVertex.Color[2]  =  1;
						NewVertex.Color[3]  =  1;

						VertexArray.emplace_back(NewVertex);

						// indices

						SurfaceIndices.emplace_back(2 + i);
						SurfaceIndices.emplace_back(1 + i);
						SurfaceIndices.emplace_back(i); // 0 + i
						SurfaceIndices.emplace_back(3 + i);
						SurfaceIndices.emplace_back(i); // 0 + i
						SurfaceIndices.emplace_back(2 + i);

						i += 4;

					}

					glm::mat4 projMat = glm::ortho(0.f, (float)view->GetViewPortWidth(), 0.f, (float)view->GetViewPortHeight(), -1.f, 1.f);

					glUseProgram(ShaderProgram);

					// sending projmat , since MVP =Proj * Model ( Model is identity )

					glUniformMatrix4fv(ModelViewProjectionMatrixLocation, 1, GL_FALSE, glm::value_ptr(projMat));
					glUniform4f(TextureColorLocation, color[0], color[1], color[2], color[3]);

					glActiveTexture(GL_TEXTURE0);
					glBindTexture(GL_TEXTURE_2D, TexId);
					glUniform1i(TextureSamplerLocation, 0);

					// Create the VAO

					glBindVertexArray(VAOid);

					// Create the Vertex Buffer Object 

					glBindBuffer(GL_ARRAY_BUFFER, VertexBufferObject);
					glBufferData(GL_ARRAY_BUFFER, VertexArray.size() * sizeof(vml::meshes::Vertex3d), &VertexArray[0], GL_DYNAMIC_DRAW);

					// Create the Index Buffer Object 

					glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, IndexBufferObject);
					glBufferData(GL_ELEMENT_ARRAY_BUFFER, SurfaceIndices.size() * sizeof(GLuint), &SurfaceIndices[0], GL_DYNAMIC_DRAW);

					glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
					glDisable(GL_CULL_FACE);
					glEnable(GL_BLEND);
					glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

					glDrawElements(GL_TRIANGLES, GLsizei(SurfaceIndices.size()), GL_UNSIGNED_INT, 0);

					glDisable(GL_BLEND);
					glEnable(GL_CULL_FACE);
					glBindTexture(GL_TEXTURE_2D, 0);

					glBindVertexArray(0);
					glBindBuffer(GL_ARRAY_BUFFER, 0);
					glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
					glUseProgram(0);

				}

				// -----------------------------------------------------------------------------

				bool Load(const std::string &file, int pixelsize)
				{
					// FreeType

					FT_Library ft;

					// All functions return a value different than 0 whenever an error occurred

					if (FT_Init_FreeType(&ft))
						vml::os::Error("ERROR::FREETYPE: Could not init FreeType Library");

					// Load font as face

					if (FT_New_Face(ft, file.c_str(), 0, &Face))
						vml::os::Error("ERROR::FREETYPE: Failed to load font %s",file.c_str());

					Slot = Face->glyph;

					PixelSize = pixelsize;

					FT_Set_Pixel_Sizes( Face,         // Font face handle
										0,            // Pixel width  (0 defaults to pixel height)
										PixelSize);   // Pixel height (0 defaults to pixel width)

					int rowWidth = 0;
					int colHeight = 0;

					// Main char set (32 - 128)

					for (int i = 32; i < 128; ++i)
					{
						if (FT_Load_Char(Face, i, FT_LOAD_RENDER))
						{
							vml::os::Trace("Loading character %c failed!\n");
							continue; // try next character
						}

						Width += Slot->bitmap.width + 2; // add the width of this glyph to our texture width

						// Note: We add 2 pixels of blank space between glyphs for padding - this helps reduce texture bleeding
						// that can occur with antialiasing

						Height = std::max(Height, (int)Slot->bitmap.rows);
					}

					// Create texture

					glGenTextures(1, &TexId);
					glActiveTexture(GL_TEXTURE0);
					glBindTexture(GL_TEXTURE_2D, TexId);
					glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

					// Set texture parameters 

					glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
					glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
					glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
					glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
					glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

					// Create an empty texture with the correct dimensions

					glTexImage2D(GL_TEXTURE_2D, 0, GL_RED, Width, Height, 0, GL_RED, GL_UNSIGNED_BYTE, NULL);

					int texPos = 0; // texture offset

					MaxHeight = -INT_MAX;

					for (int i = 32; i < 128; ++i)
					{

						if (FT_Load_Char(Face, i, FT_LOAD_RENDER))
							continue;

						// Add this character glyph to our texture

						glTexSubImage2D(GL_TEXTURE_2D, 0, texPos, 0, 1, Slot->bitmap.rows, GL_RED, GL_UNSIGNED_BYTE, (char)0); // padding
						glTexSubImage2D(GL_TEXTURE_2D, 0, texPos, 0, Slot->bitmap.width, Slot->bitmap.rows, GL_RED, GL_UNSIGNED_BYTE, Slot->bitmap.buffer);
						glTexSubImage2D(GL_TEXTURE_2D, 0, texPos, 0, 1, Slot->bitmap.rows, GL_RED, GL_UNSIGNED_BYTE, (char)0); // padding

						// Store glyph info in our char array for this pixel size

						Chars[i].advanceX = Slot->advance.x >> 6;
						Chars[i].advanceY = Slot->advance.y >> 6;
						Chars[i].bitmapWidth = Slot->bitmap.width;
						Chars[i].bitmapHeight = Slot->bitmap.rows;
						Chars[i].bitmapLeft = Slot->bitmap_left;
						Chars[i].bitmapTop = Slot->bitmap_top;
						Chars[i].xOffset = (float)texPos / (float)Width;

						// get maximum char height
						if (Chars[i].bitmapHeight > MaxHeight) MaxHeight = Chars[i].bitmapHeight;

						// Increase texture offset
						texPos += Slot->bitmap.width + 2;
					}

					Initted = true;

					return true;
				}

				// ------------------------------------------------------------------------------------------
				// ctor / dtor

				GlFont(const std::string &resourcefilename, void *args) : vml::Asset(resourcefilename, "Font", args)
				{
					VAOid              = 0;
					VertexBufferObject = 0;
					IndexBufferObject  = 0;
					TexId              = 0;
					Width              = 0;
					Height             = 0;
					Initted            = false;
					PixelSize          = 0;
					FontShader         = nullptr;
					MaxHeight          = -INT_MAX;
					MVP                = glm::mat4(1.0f);
			
					// load shader

					FontShader = vml::ShaderStore->Load("font\\font.shd");
					ShaderProgram = FontShader->GetID();
					ModelViewProjectionMatrixLocation = glGetUniformLocation(ShaderProgram, "ModelViewProjectionMatrix");
					TextureColorLocation = glGetUniformLocation(ShaderProgram, "TextColor");
					TextureSamplerLocation = glGetUniformLocation(ShaderProgram, "TextureSampler");

					// Create the VAO

					glGenVertexArrays(1, &VAOid);
					glBindVertexArray(VAOid);

					// Create the Vertex Buffer Object 

					glGenBuffers(1, &VertexBufferObject);
					glBindBuffer(GL_ARRAY_BUFFER, VertexBufferObject);

					// Create the Index Buffer Object 

					glGenBuffers(1, &IndexBufferObject);
					glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, IndexBufferObject);

					// Map the generic vertex attributes used by the mesh's shader program to
					// the mesh's vertex data stored in the vertex buffer object.

					GLuint AttributePosition = vml::shaders::GlShaderProgram::ATTRIBUTE_POSITION;
					GLuint AttributeNormal = vml::shaders::GlShaderProgram::ATTRIBUTE_NORMAL;
					GLuint AttributeTexCoord = vml::shaders::GlShaderProgram::ATTRIBUTE_TEXCOORD;
					GLuint AttributeColor = vml::shaders::GlShaderProgram::ATTRIBUTE_COLOR;

					glEnableVertexAttribArray(AttributePosition);
					glEnableVertexAttribArray(AttributeNormal);
					glEnableVertexAttribArray(AttributeTexCoord);
					glEnableVertexAttribArray(AttributeColor);

					glVertexAttribPointer(AttributePosition, 4, GL_FLOAT, GL_FALSE, sizeof(vml::meshes::Vertex3d), (GLubyte*)0 + 0 * sizeof(GLfloat));
					glVertexAttribPointer(AttributeNormal, 3, GL_FLOAT, GL_FALSE, sizeof(vml::meshes::Vertex3d), (GLubyte*)0 + 4 * sizeof(GLfloat));
					glVertexAttribPointer(AttributeTexCoord, 2, GL_FLOAT, GL_FALSE, sizeof(vml::meshes::Vertex3d), (GLubyte*)0 + 7 * sizeof(GLfloat));
					glVertexAttribPointer(AttributeColor, 4, GL_FLOAT, GL_FALSE, sizeof(vml::meshes::Vertex3d), (GLubyte*)0 + 9 * sizeof(GLfloat));

					// unbinds buffers

					glBindTexture(GL_TEXTURE_2D, 0);
					glBindVertexArray(0);
					glBindBuffer(GL_ARRAY_BUFFER, 0);
					glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
					glUseProgram(0);
					
					// acutally load the font with correct size

					GlFontArgs *pArgs = (GlFontArgs*)args;

					Load(resourcefilename, pArgs->GetSize());
				

				}

				~GlFont()
				{
					if (TexId) { glDeleteTextures(1, &TexId); TexId = 0; }
					if (VAOid) { glDeleteVertexArrays(1, &VAOid); VAOid = 0; }
					if (IndexBufferObject) { glDeleteBuffers(1, &IndexBufferObject); IndexBufferObject = 0; }
					if (VertexBufferObject) { glDeleteBuffers(1, &VertexBufferObject); VertexBufferObject = 0; }
					Log.Out("GlFont", "Releasing instance of GLFont", ResourceFileName.c_str());
				}

		};

	}

}
