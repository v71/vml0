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

/////////////////////////////////////////////////////////////////
// directional light


namespace vml
{
	namespace lighttype
	{
		/////////////////////////////////////////////////////////////////
		// directional light

		class DirectionalLight
		{

			public:

				//------------------------------------------------
				// light properties

				glm::vec4 Ambient;
				glm::vec4 Diffuse;
				glm::vec4 Specular;
				glm::vec4 Direction;
				glm::vec4 CameraSpaceDirection;
				float Power;

				//------------------------------------------------
				// ctor / dtor

				DirectionalLight()
				{
					Ambient				 = glm::vec4(1, 1, 1, 1);
					Diffuse				 = glm::vec4(1, 1, 1, 1);
					Specular			 = glm::vec4(1, 1, 1, 1);
					Direction		     = glm::vec4(0, 0, 0, 1);
					CameraSpaceDirection = glm::vec4(0, 0, 0, 1);
					Power = 1.0f;
				}

				DirectionalLight(const glm::vec4 ambient,
								 const glm::vec4 diffuse,
								 const glm::vec4 specular,
								 const glm::vec4 direction,
								 float power)
				{
					Ambient   = ambient;
					Diffuse   = diffuse;
					Specular  = specular;
					Direction = direction;
					Power     = power;
				}

				~DirectionalLight()
				{}

		};

		/////////////////////////////////////////////////////////////////
		// point light

		class PointLight
		{
			public:

				//------------------------------------------------
				// light properties

				glm::vec4 Ambient;
				glm::vec4 Diffuse;
				glm::vec4 Specular;
				glm::vec4 Position;
				glm::vec4 CameraSpacePosition;
				float	  Power;
				float	  Kq;

				//------------------------------------------------
				// ctor / dtor

				PointLight()
				{
					Ambient				= glm::vec4(1, 1, 1, 1);
					Diffuse				= glm::vec4(1, 1, 1, 1);
					Specular			= glm::vec4(1, 1, 1, 1);
					Position			= glm::vec4(0, 0, 0, 1);
					CameraSpacePosition = glm::vec4(0, 0, 0, 1);
					Power				= 1.0f;
					Kq					= 0;
				}

				PointLight(const glm::vec4 ambient,
							const glm::vec4 diffuse,
							const glm::vec4 specular,
							const glm::vec4 position,
							float power,
							float kq)
				{
					Ambient  = ambient;
					Diffuse  = diffuse;
					Specular = specular;
					Position = position;
					Power    = power;
					Kq       = kq;
				}

				~PointLight()
				{}
		};
	
	
		/////////////////////////////////////////////////////////////////
		// physically based rednering light

		class PbrLight
		{
			public:

				//------------------------------------------------
				// light properties

				glm::vec3 Color;
				glm::vec3 Position;
				float	  Power;

				//------------------------------------------------
				// ctor / dtor

				PbrLight()
				{
					Power    = 500.0f;
					Color    = glm::vec3(1, 1, 1) * Power;
					Position = glm::vec3(0, 0, 0);
				}

				~PbrLight()
				{}
		};

		/////////////////////////////////////////////////////////////////////////////////////////////
		// Physically based render material

		class GlPBRMaterial
		{
			private:

			public:
				
				glm::vec3 Albedo;
				float Metallic;
				float Roughness;
				float AO;

				// ---------------------------------------------------------------
				// ctor / dtor

				GlPBRMaterial()
				{
					/*
					Albedo    = glm::vec3(0.5f, 0.5f, 1);
					AO	      = 0.5f;
					Metallic  = 1;
					Roughness = 0.5f;
					*/
					Albedo    = glm::vec3(1, 1, 1);
					AO        = 1;
					Metallic  = 1;
					Roughness = 0.5f;
					//Roughness = 1;

				}

				~GlPBRMaterial()
				{
				}

		};

	}
}
