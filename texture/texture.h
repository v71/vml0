#pragma once


///////////////////////////////////////////////////////////////////////////////////////////////

namespace vml
{
	namespace textures
	{
		/////////////////////////////////////////////////////////
		// shader argument class, used only for 
		// consistency around other managed classes

		class TextureArgs
		{
			private:

					GLenum		TextureType;			
					GLuint		MipMapsGenerated;
					GLuint		Minification;
					GLuint		Magnification;
					GLuint		RepeatU;
					GLuint		RepeatV;
					GLenum		Format;
					GLboolean	Resident;

			public:

				GLenum		GetTextureType()      const { return TextureType; }
				GLuint		GetMipMapsGenerated() const { return MipMapsGenerated; }
				GLuint		GetMinification()     const { return Minification; }
				GLuint		GetMagnification()    const { return Magnification; }
				GLuint		GetRepeatU()          const { return RepeatU; }
				GLuint		GetRepeatV()          const { return RepeatV; }
				GLenum		GetFormat()           const { return Format; }
				GLboolean	GetResident()         const { return Resident; }
				
				// -----------------------------------------------------------------------
				// ctor / dtor

				TextureArgs(GLenum    texturetype,
					        GLuint    repeatu, 
					        GLuint    repeatv,
							GLenum    format,
							GLuint    mipmapsgenerated,
							GLuint    minification,
							GLuint    magnification,
							GLboolean resident)
				{
					TextureType      =texturetype;
					MipMapsGenerated =mipmapsgenerated;
					Minification     =minification;
					Magnification    =magnification;
					RepeatU          =repeatu;
					RepeatV          =repeatv;
					Format           =format;
					Resident         =resident;
				}
				
				~TextureArgs()
				{}
		};

		////////////////////////////////////////////////////////////////
		// Texture class asset

		class Texture : public vml::Asset
		{

			private:

				int			Width;					// Texture width
				int			Height;					// Texture height
				GLuint		Id;						// Texture Id
				GLuint		BPP;					// Texture bytes per pixel
				GLenum		TextureType;			// Texture Type ( GL_TEXTUTRE_2D,... )
				GLuint		MipMapsGenerated;
				GLuint		Minification;
				GLuint		Magnification;
				GLuint		RepeatU;
				GLuint		RepeatV;
				GLenum		Format;
				GLboolean	Resident;
				GLfloat		Anisotropy;

				// --------------------------------------------------------------------------
				// create texture according to specified parameters

				void CreateTexture2dFromData(const std::string &resourcefilename,
											 BYTE* data,
											 int w,
											 int h,
											 int bpp,
											 int texturetype,
											 int repeatu = TEXTURE_REPEAT_S,
										     int repeatv = TEXTURE_REPEAT_T,
											 int generatemipmaps = TEXTURE_MIPMAP_TRUE,
										 	 int magnification = TEXTURE_FILTER_MAG_BILINEAR,
											 int minification = TEXTURE_FILTER_MIN_TRILINEAR,
											 int resident = TEXTURE_RESIDENT_FALSE)
				{
					// set parameters for this texture

					Width = w;
					Height = h;
					BPP = bpp;

					/*
					vml::CMessage::Trace("%s\n", resourcefilename.c_str());
					vml::CMessage::Trace("repeat u : %d\n", repeatu);
					vml::CMessage::Trace("repeat v : %d\n", repeatv);
					vml::CMessage::Trace("mipmaps : %d\n", generatemipmaps);
					vml::CMessage::Trace("mag : %d\n", magnification);
					vml::CMessage::Trace("min : %d\n", minification);
					vml::CMessage::Trace("res : %d\n", resident);
					*/

					if ( bpp != 1 && 
						 bpp != 3 && 
						 bpp != 4 )
							vml::os::Error("Invalid Bpp for texture %s is out of range", GetResourceFileName().c_str());

					if (texturetype != TEXTURE_2D )
							vml::os::Error("Invalid Texture type for texture %s is out of range", GetResourceFileName().c_str());
					
					if (repeatu != TEXTURE_REPEAT_S &&
						repeatu != TEXTURE_MIRRORED_S &&
						repeatu != TEXTURE_CLAMP_TO_EDGE_S &&
						repeatu != TEXTURE_CLAMP_TO_BORDER_S)
							vml::os::Error("RepeatU value for texture %s is out of range", GetResourceFileName().c_str());

					if (repeatv != TEXTURE_REPEAT_T &&
						repeatv != TEXTURE_MIRRORED_T &&
						repeatv != TEXTURE_CLAMP_TO_EDGE_T &&
						repeatv != TEXTURE_CLAMP_TO_BORDER_T)
							vml::os::Error("RepeatV value for texture %s is out of range", GetResourceFileName().c_str());

					if (magnification != TEXTURE_FILTER_MAG_NEAREST &&
					    magnification != TEXTURE_FILTER_MAG_BILINEAR)
							vml::os::Error("Mag value for texture %s is out of range", GetResourceFileName().c_str());

					if (minification != TEXTURE_FILTER_MIN_NEAREST &&
						minification != TEXTURE_FILTER_MIN_BILINEAR &&
						minification != TEXTURE_FILTER_MIN_NEAREST_MIPMAP &&
						minification != TEXTURE_FILTER_MIN_BILINEAR_MIPMAP &&
						minification != TEXTURE_FILTER_MIN_TRILINEAR)
							vml::os::Error("Min value for texture %s is out of range", GetResourceFileName().c_str());

					if (generatemipmaps != TEXTURE_MIPMAP_TRUE && 
						generatemipmaps != TEXTURE_MIPMAP_FALSE )
							vml::os::Error("GenerateMipMaps value for texture %s is out of range", GetResourceFileName().c_str());

					if (resident != TEXTURE_RESIDENT_TRUE &&
						resident != TEXTURE_RESIDENT_FALSE )
							vml::os::Error("Resident value for texture %s is out of range", GetResourceFileName().c_str());

					// generate texture

					glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
					glGenTextures(1, &Id);
					glBindTexture(GL_TEXTURE_2D, Id);

					// byte per pixel

					if (BPP == 1) Format = GL_RED;
					if (BPP == 3) Format = GL_RGB;
					if (BPP == 4) Format = GL_RGBA;

					// texture types

					if (texturetype == TEXTURE_2D)
						TextureType = GL_TEXTURE_2D;

					// setup texture wrapping to repeat
					
					if (repeatu == TEXTURE_REPEAT_S)
						glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
					if (repeatu == TEXTURE_MIRRORED_S)
						glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_MIRRORED_REPEAT);
					if (repeatu == TEXTURE_CLAMP_TO_EDGE_S)
						glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
					if (repeatu == TEXTURE_CLAMP_TO_BORDER_S)
						glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);

					if (repeatv == TEXTURE_REPEAT_T)
						glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
					if (repeatv == TEXTURE_MIRRORED_T)
						glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_MIRRORED_REPEAT);
					if (repeatv == TEXTURE_CLAMP_TO_EDGE_T)
						glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
					if (repeatv == TEXTURE_CLAMP_TO_BORDER_T)
						glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);

					// setup mipmapping

					// Set magnification filter

					if (magnification == TEXTURE_FILTER_MAG_NEAREST)
						glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
					else if (magnification == TEXTURE_FILTER_MAG_BILINEAR)
						glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

					// Set minification filter

					if (minification == TEXTURE_FILTER_MIN_NEAREST)
						glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
					else if (minification == TEXTURE_FILTER_MIN_BILINEAR)
						glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
					else if (minification == TEXTURE_FILTER_MIN_NEAREST_MIPMAP)
						glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST_MIPMAP_NEAREST);
					else if (minification == TEXTURE_FILTER_MIN_BILINEAR_MIPMAP)
						glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_NEAREST);
					else if (minification == TEXTURE_FILTER_MIN_TRILINEAR)
						glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);

					// sets max anisotropy

					glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAX_ANISOTROPY_EXT, Anisotropy);

					// generate texture

					glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, Format, GL_UNSIGNED_BYTE, data);

					// generate mipmaps

					if (generatemipmaps == TEXTURE_MIPMAP_TRUE)
					{

						glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_BASE_LEVEL, 0);
						glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, 4);

						// create 2d mipmaps for the minifying function

						glGenerateMipmap(GL_TEXTURE_2D);

						MipMapsGenerated = generatemipmaps;
						Minification = minification;
						Magnification = magnification;

					}

					// checks if texture is resident

					if (resident == TEXTURE_RESIDENT_TRUE)
					{
						GLboolean QueryList[1];
						GLuint TextureNames[] = { Id };
						glAreTexturesResident(1, TextureNames, QueryList);
						GLboolean QueryResidence = QueryList[0];
						if (QueryResidence == GL_TRUE) Resident = TEXTURE_RESIDENT_TRUE;
						else Resident = TEXTURE_RESIDENT_FALSE;
					}

					glBindTexture(GL_TEXTURE_2D, 0);
						
				}

			
			public:

				// ------------------------------------------------------------
				// texture types

				static const unsigned int TEXTURE_2D						= 0;	// GL_TEXTURE_2D

				// ------------------------------------------------------------
				// texture filtering flags

				static const unsigned int TEXTURE_FILTER_MAG_NEAREST		 = 0;	// Nearest criterion for magnification
				static const unsigned int TEXTURE_FILTER_MAG_BILINEAR		 = 1;	// Bilinear criterion for magnification
				static const unsigned int TEXTURE_FILTER_MIN_NEAREST		 = 2;	// Nearest criterion for minification
				static const unsigned int TEXTURE_FILTER_MIN_BILINEAR		 = 3;	// Bilinear criterion for minification
				static const unsigned int TEXTURE_FILTER_MIN_NEAREST_MIPMAP  = 4;	// Nearest criterion for minification, but on closest mipmap
				static const unsigned int TEXTURE_FILTER_MIN_BILINEAR_MIPMAP = 5;	// Bilinear criterion for minification, but on closest mipmap
				static const unsigned int TEXTURE_FILTER_MIN_TRILINEAR		 = 6;	// Bilinear criterion for minification on two closest mipmaps, then averaged

				// ------------------------------------------------------------
				// GL_REPEAT:			The integer part of the coordinate will be ignored and a repeating pattern is formed.
				// GL_MIRRORED_REPEAT : The texture will also be repeated, but it will be mirrored when the integer 
				//						part of the coordinate is odd.
				// GL_CLAMP_TO_EDGE :   The coordinate will simply be clamped between 0 and 1.
				// GL_CLAMP_TO_BORDER : The
				
				static const unsigned int TEXTURE_REPEAT_S					 = 0;			// texture repeat for u coordinate
				static const unsigned int TEXTURE_REPEAT_T					 = 1;			// texture repeat for v coordinate
				static const unsigned int TEXTURE_MIRRORED_S				 = 2;			// texture mirrored for u coordinate
				static const unsigned int TEXTURE_MIRRORED_T				 = 3;			// texture mirrored for v coordinate
				static const unsigned int TEXTURE_CLAMP_TO_EDGE_S			 = 4;			// texture clamp tp edge for u coordinate
				static const unsigned int TEXTURE_CLAMP_TO_EDGE_T			 = 5;			// texture clamp tp edge for v coordinate
				static const unsigned int TEXTURE_CLAMP_TO_BORDER_S			 = 6;			// texture clamp to border for u coordinate
				static const unsigned int TEXTURE_CLAMP_TO_BORDER_T			 = 7;			// texture clamp to border for u coordinate

				// ------------------------------------------------------------
				// texture mipmap boolean flags

				static const unsigned int TEXTURE_MIPMAP_FALSE				 = 0;
				static const unsigned int TEXTURE_MIPMAP_TRUE				 = 1;

				// ------------------------------------------------------------
				// texture residence query flags

				static const unsigned int TEXTURE_RESIDENT_FALSE			 = 0;
				static const unsigned int TEXTURE_RESIDENT_TRUE				 = 1;
				
				// -----------------------------------------------------------------
				//	Binds texture to texture unit 

				void BindTexture(int TextureUnit = 0)
				{
					glActiveTexture(GL_TEXTURE0 + TextureUnit);
					glBindTexture(GL_TEXTURE_2D, Id);
				}

				//----------------------------------------------------------------
					// dump info

				const std::string Dump()
				{
					std::string text = vml::strings::StringFormat::Text("FileName : {0}\n", ResourceFileName.c_str());
					text += vml::strings::StringFormat::Text("Width : {0}\n", Width);
					text += vml::strings::StringFormat::Text("Height : {0}\n", Height);
					text += vml::strings::StringFormat::Text("TextureType : {0}\n", TextureType);
					text += vml::strings::StringFormat::Text("Id : {0}\n", Id);
					text += vml::strings::StringFormat::Text("BPP : {0}\n", BPP);
					text += vml::strings::StringFormat::Text("MipMapsGenerated : {0}\n", MipMapsGenerated);
					text += vml::strings::StringFormat::Text("Minification : {0}\n", Minification);
					text += vml::strings::StringFormat::Text("Magnification : {0}\n", Magnification);
					text += vml::strings::StringFormat::Text("RepeatU : {0}\n", RepeatU);
					text += vml::strings::StringFormat::Text("RepeatV : {0}\n", RepeatV);
					text += vml::strings::StringFormat::Text("Format : {0}\n", Format);
					text += vml::strings::StringFormat::Text("Residen : {0}\n", Resident);
					text += vml::strings::StringFormat::Text("Anisotropy : {0}\n", Anisotropy);
					text += vml::strings::StringFormat::Text("Instances : {0}\n", GetInstancesCount());
					return text;
				}

				// -----------------------------------------------------------
				// query functions

				constexpr GLuint		GetMinificationFilter() const { return Minification; }
				constexpr GLuint		GetMagnificationFilter() const { return Magnification; }
				constexpr unsigned int	GetWidth() const { return Width; }
				constexpr unsigned int	GetHeight() const { return Height; }
				constexpr unsigned int	GetBPP() const { return BPP; }
				constexpr unsigned int	AreMipMapsGenerated() const { return MipMapsGenerated; }
				constexpr GLboolean     IsResident() const { return Resident; }
				constexpr GLuint		GetID() const { return Id; }
				constexpr GLenum		GetFormat() const { return Format; }
				constexpr GLfloat		GetAnisotropy() const { return Anisotropy; }
				constexpr float		    GetAspectRatio() const { return (float)Width / (float)Height; }
				constexpr unsigned int 	GetBounds() const { return Width*Height; }
				constexpr GLenum		GetTextureType() const { return TextureType;  }

				// ---------------------------------------------------------
				// ctor / dtor

				Texture(const std::string &resourcefilename, void *args=nullptr) : Asset(resourcefilename,"Texture",args)
				{
					
					// uses raii paradigm to load shader resource
					// ResourceFileName is initted in base class

					MipMapsGenerated = TEXTURE_MIPMAP_FALSE;
					Resident		 = TEXTURE_RESIDENT_FALSE;
					RepeatU			 = TEXTURE_CLAMP_TO_EDGE_S;
					RepeatV			 = TEXTURE_CLAMP_TO_EDGE_T;
					Anisotropy		 = 16.0f;
					Width			 = 0;
					Height			 = 0;
					BPP				 = 0;
					Id				 = 0;
					Format			 = 0;
					TextureType		 = GL_INVALID_ENUM;
					Minification     = TEXTURE_FILTER_MIN_TRILINEAR;
					Magnification    = TEXTURE_FILTER_MAG_BILINEAR;
					
					// if args is null , then the texure is uploaded with defaults parms

					int w, h, bpp;

					unsigned char *data = stbi_load(ResourceFileName.c_str(), &w, &h, &bpp, 0);

					if (data == nullptr)
						vml::os::Error("failed loading image %s [ %s ]", ResourceFileName.c_str(), stbi_failure_reason());

					// create opengl texture

					CreateTexture2dFromData(ResourceFileName,
											data,
											w, h, bpp,
											TEXTURE_2D,
											RepeatU,
											RepeatV,
											TEXTURE_MIPMAP_TRUE,
											Magnification,
											Minification,
											TEXTURE_RESIDENT_FALSE);

					// free image data

					stbi_image_free(data);
				}

				~Texture()
				{
					if (Id)glDeleteTextures(1, &Id);
					Log.Out("Texture", "Releasing instance of Texture", ResourceFileName.c_str());
				}

		};
	
	}	// end of image namespace

} // end of vml namespace
