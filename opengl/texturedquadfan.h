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

///////////////////////////////////////////////////////////////////////////////////
// draw a textured quad

namespace vml
{

	namespace overlays
	{

		/////////////////////////////////////////////////////////////////
		// textured quad fan mesh

		class TexturedQuadFan : public vml::overlays::EffectOverlay
		{
			private:
				
				int Step;

			public:

				// ---------------------------------------------------------------
				//

				void Create(const int step,const std::string &resourcefilename, const std::string &texturename)
				{
					
					Step = step;

					if (Step < 2)  Step = 2;
					if (Step > 32) Step = 32;

					Begin(resourcefilename, texturename);

					float rad = 0.0f;
					size_t i = 0;
					float radstep = 180.0f *vml::math::DEGTORAD / float(Step);

					for (size_t j = 0; j < Step; ++j)
					{

						glm::vec3 p1(-0.5, 0,  0.5);
						glm::vec3 p2( 0.5, 0,  0.5);
						glm::vec3 p3( 0.5, 0, -0.5);
						glm::vec3 p4(-0.5, 0, -0.5);

						float sx = sin(rad);
						float cx = cos(rad);

						glm::mat3 m(1, 0, 0,
									0, cx, -sx,
									0, sx, cx);

						glm::vec3 r1 = p1 * m;
						glm::vec3 r2 = p2 * m;
						glm::vec3 r3 = p3 * m;
						glm::vec3 r4 = p4 * m;

						glm::vec3 nr1 = glm::vec3(0, 1, 0) * m;
						glm::vec3 nr2 = glm::vec3(0, 1, 0) * m;
						glm::vec3 nr3 = glm::vec3(0, 1, 0) * m;
						glm::vec3 nr4 = glm::vec3(0, 1, 0) * m;

						glm::vec2 uv1 = glm::vec2(1, 1);
						glm::vec2 uv2 = glm::vec2(0, 1);
						glm::vec2 uv3 = glm::vec2(0, 0);
						glm::vec2 uv4 = glm::vec2(1, 0);

						AddVertex(r1, nr1, uv1);
						AddVertex(r2, nr2, uv2);
						AddVertex(r3, nr3, uv3);
						AddVertex(r4, nr4, uv4);

						SurfaceIndices.emplace_back(i);
						SurfaceIndices.emplace_back(i + 1);
						SurfaceIndices.emplace_back(i + 2);
						SurfaceIndices.emplace_back(i);
						SurfaceIndices.emplace_back(i + 2);
						SurfaceIndices.emplace_back(i + 3);

						rad += radstep;

						i += 4;

					}

					End();

				}

				// ---------------------------------------------------------------
				// constructors / destructors

				TexturedQuadFan()
				{
					Step = 2;
				}

				~TexturedQuadFan()
				{
				}

		};

		/////////////////////////////////////////////////////////////////
		// textured quad fan mesh

		class TexturedCylinder : public vml::overlays::EffectOverlay
		{
			private:
				
				int Step;

				// ---------------------------------------------------------------
				//

				void CreateMuzzleFlash()
				{

					float rad;
					float radstep;
					float sx, cx;
					float du,d;
					float px, py, pz;
					float nx, ny, nz;

					radstep = 360.0f *vml::math::DEGTORAD / float(Step);
					rad = 0.0f;
					du = (1.0f / (float)Step);

					for (size_t i = 0; i < Step; i++)
					{

						sx = sin(rad);
						cx = cos(rad);

						pz =  sx;
						py =  cx;
						px =  0.5f;

						d = sqrtf( px * px + py * py + pz * pz);
						if (d > -vml::math::EPSILON && d < vml::math::EPSILON)
							d = vml::math::EPSILON;
						d = 1.0f / d;
						nx = px * d;
						ny = py * d;
						nz = pz * d;

						AddVertex(glm::vec3(px, py, pz), glm::vec3(nx, ny, nz), glm::vec2(du*float(i), 0));

						pz = sx;
						py = cx;
						px =-0.5f;

						d = sqrtf(px * px + py * py + pz * pz);
						if (d > -vml::math::EPSILON && d < vml::math::EPSILON)
							d = vml::math::EPSILON;
						d = 1.0f / d;
						nx = px * d;
						ny = py * d;
						nz = pz * d;

						AddVertex(glm::vec3(px, py, pz), glm::vec3(nx, ny, nz), glm::vec2(du*float(i), 1));

						rad += radstep;

					}

					// last 2 triangles closing the mesh

					sx = sin(rad);
					cx = cos(rad);

					pz = sx;
					py = cx;
					px = 0.5f;

					d = sqrtf(px * px + py * py + pz * pz);
					if (d > -vml::math::EPSILON && d < vml::math::EPSILON)
						d = vml::math::EPSILON;
					d = 1.0f / d;
					nx = px * d;
					ny = py * d;
					nz = pz * d;

					AddVertex(glm::vec3(px, py, pz), glm::vec3(nx, ny, nz), glm::vec2(du*Step, 0));

					pz = sx;
					py = cx;
					px = -0.5f;

					d = sqrtf(px * px + py * py + pz * pz);
					if (d > -vml::math::EPSILON && d < vml::math::EPSILON)
						d = vml::math::EPSILON;
					d = 1.0f / d;
					nx = px * d;
					ny = py * d;
					nz = pz * d;

					AddVertex(glm::vec3(px, py, pz), glm::vec3(nx, ny, nz), glm::vec2(du*Step, 1));

					//
					
					for (size_t i=0,j = 0; j < Step; j++, i+=2)
					{
						SurfaceIndices.emplace_back(i + 1);
						SurfaceIndices.emplace_back(i + 2);
						SurfaceIndices.emplace_back(i);
						SurfaceIndices.emplace_back(i + 3);
						SurfaceIndices.emplace_back(i + 2);
						SurfaceIndices.emplace_back(i + 1);
					}

				}

			public:

				// ---------------------------------------------------------------
				//

				void Create(unsigned int step,const std::string &resourcefilename, const std::string &texturename)
				{

					Step = step;

					Begin(resourcefilename, texturename);

					CreateMuzzleFlash();

					End();

				}

				// ---------------------------------------------------------------
				// constructors / destructors

				TexturedCylinder()
				{
					Step = 8;
				}

				~TexturedCylinder()
				{
				}

		};

		/////////////////////////////////////////////////////////////////
		// textured quad fan mesh

		class TexturedCone : public vml::overlays::EffectOverlay
		{
			private:

				int Step;
				float F;

				// ---------------------------------------------------------------
				//

				void CreateMuzzleFlash()
				{

					float rad;
					float radstep;
					float sx, cx;
					float du, d;
					float px, py, pz;
					float nx, ny, nz;

					radstep = 360.0f *vml::math::DEGTORAD / float(Step);
					rad = 0.0f;
					du = (1.0f / (float)Step);

					for (size_t i = 0; i < Step; i++)
					{

						sx = sin(rad);
						cx = cos(rad);

						px = sx*F;
						py = cx*F;
						pz = 0.5f;

						d = sqrtf(px * px + py * py + pz * pz);
						if (d > -vml::math::EPSILON && d < vml::math::EPSILON)
							d = vml::math::EPSILON;
						d = 1.0f / d;
						
						nx = px * d;
						ny = py * d;
						nz = pz * d;

						AddVertex(glm::vec3(py, px, pz), glm::vec3(nx, ny, nz), glm::vec2(du*float(i), 1));

						px = sx;
						py = cx;
						pz = -0.5f;

						d = sqrtf(px * px + py * py + pz * pz);
						if (d > -vml::math::EPSILON && d < vml::math::EPSILON)
							d = vml::math::EPSILON;
						d = 1.0f / d;
					
						nx = px * d;
						ny = py * d;
						nz = pz * d;

						AddVertex(glm::vec3(py, px, pz), glm::vec3(nx, ny, nz), glm::vec2(du*float(i), 0));

						rad += radstep;

					}

					// last 2 triangles closing the mesh

					sx = sin(rad);
					cx = cos(rad);

					px = sx*F;
					py = cx*F;
					pz = 0.5f;

					d = sqrtf(px * px + py * py + pz * pz);
					if (d > -vml::math::EPSILON && d < vml::math::EPSILON)
						d = vml::math::EPSILON;
					d = 1.0f / d;
					
					nx = px * d;
					ny = py * d;
					nz = pz * d;

					AddVertex(glm::vec3(py, px, pz), glm::vec3(nx, ny, nz), glm::vec2(du*Step, 1));

					px = sx;
					py = cx;
					pz = -0.5f;

					d = sqrtf(px * px + py * py + pz * pz);
					if (d > -vml::math::EPSILON && d < vml::math::EPSILON)
						d = vml::math::EPSILON;
					d = 1.0f / d;
					
					nx = px * d;
					ny = py * d;
					nz = pz * d;

					AddVertex(glm::vec3(py, px, pz), glm::vec3(nx, ny, nz), glm::vec2(du*Step, 0));

					//

					for (size_t i = 0, j = 0; j < Step; j++, i += 2)
					{
						SurfaceIndices.emplace_back(i + 1);
						SurfaceIndices.emplace_back(i + 2);
						SurfaceIndices.emplace_back(i);
						SurfaceIndices.emplace_back(i + 3);
						SurfaceIndices.emplace_back(i + 2);
						SurfaceIndices.emplace_back(i + 1);
					}

				}

			public:

				// ---------------------------------------------------------------
				//

				void Create(unsigned int step,const std::string &resourcefilename, const std::string &texturename)
				{

					Step = step;

					Begin(resourcefilename, texturename);

					CreateMuzzleFlash();

					End();

				}

				// ---------------------------------------------------------------
				// constructors / destructors

				TexturedCone()
				{
					Step = 8;
					F = 20;
				}

				~TexturedCone()
				{
				}

		};

		/////////////////////////////////////////////////////////////////
		// textured quad fan mesh

		class TexturedCone4 : public vml::overlays::EffectOverlay
		{
			private:

			public:

				// ---------------------------------------------------------------
				// 4 vertices

				void Create(const std::string &resourcefilename, const std::string &texturename)
				{

					Begin(resourcefilename, texturename);

					AddVertex(glm::vec3(-0.707107, -0.400000,  0.707107), glm::vec3( 0.000000, 0.333307,  0.942818), glm::vec2(0.999900, 0.999900));
					AddVertex(glm::vec3(-0.707107, -0.400000, -0.707107), glm::vec3(-0.000000, 0.333307, -0.942818), glm::vec2(0.999900, 0.000100));
					AddVertex(glm::vec3( 0.707107, -0.400000, -0.707107), glm::vec3( 0.942818, 0.333307, -0.000000), glm::vec2(0.000100, 0.000100));
					AddVertex(glm::vec3( 0.707107, -0.400000,  0.707107), glm::vec3( 0.000000, 0.333307,  0.942818), glm::vec2(0.000100, 0.999900));
					AddVertex(glm::vec3( 0.000000,  1.600000, -0.000000), glm::vec3( 0.000000, 0.333307,  0.942818), glm::vec2(0.500000, 0.500000));

					SurfaceIndices.emplace_back(0); SurfaceIndices.emplace_back(4); SurfaceIndices.emplace_back(1);
					SurfaceIndices.emplace_back(1); SurfaceIndices.emplace_back(4); SurfaceIndices.emplace_back(2);
					SurfaceIndices.emplace_back(2); SurfaceIndices.emplace_back(4); SurfaceIndices.emplace_back(3);
					SurfaceIndices.emplace_back(3); SurfaceIndices.emplace_back(4); SurfaceIndices.emplace_back(0);

					End();

				}

				// ---------------------------------------------------------------
				// constructors / destructors

				TexturedCone4()
				{
				}

				~TexturedCone4()
				{
				}

		};

		/////////////////////////////////////////////////////////////////
		// textured quad fan mesh

		class TexturedCone8 : public vml::overlays::EffectOverlay
		{
			private:

			public:

				// ---------------------------------------------------------------
				// 8 vertices

				void Create(const std::string &resourcefilename, const std::string &texturename)
				{

					Begin(resourcefilename, texturename);

					AddVertex(glm::vec3( 0.381909, -0.002427, -0.924200), glm::vec3(-0.347400, 0.419400, -0.838700), glm::vec2(0.292935, 0.000100));
					AddVertex(glm::vec3( 0.923558, -0.002427, -0.383458), glm::vec3( 0.838700, 0.419400, -0.347400), glm::vec2(0.000100, 0.292934));
					AddVertex(glm::vec3( 0.924200, -0.002427,  0.381909), glm::vec3( 0.838700, 0.419400,  0.347400), glm::vec2(0.000100, 0.707065));
					AddVertex(glm::vec3( 0.383458, -0.002427,  0.923558), glm::vec3( 0.347400, 0.419400,  0.838700), glm::vec2(0.292935, 0.999900));
					AddVertex(glm::vec3(-0.381909, -0.002427,  0.924200), glm::vec3(-0.347400, 0.419400,  0.838700), glm::vec2(0.707065, 0.999900));
					AddVertex(glm::vec3(-0.923558, -0.002427,  0.383458), glm::vec3(-0.838700, 0.419400,  0.347400), glm::vec2(0.999900, 0.707065));
					AddVertex(glm::vec3(-0.924200, -0.002427, -0.381909), glm::vec3(-0.838700, 0.419400, -0.347400), glm::vec2(0.999900, 0.292935));
					AddVertex(glm::vec3(-0.383458, -0.002427, -0.923558), glm::vec3(-0.347400, 0.419400, -0.838700), glm::vec2(0.707065, 0.000100));
					AddVertex(glm::vec3( 0.000000,  1.997573,  0.000000), glm::vec3(-0.347400, 0.419400, -0.838700), glm::vec2(0.500000, 0.500000));

					SurfaceIndices.emplace_back(0); SurfaceIndices.emplace_back(8); SurfaceIndices.emplace_back(1);
					SurfaceIndices.emplace_back(1); SurfaceIndices.emplace_back(8); SurfaceIndices.emplace_back(2);
					SurfaceIndices.emplace_back(2); SurfaceIndices.emplace_back(8); SurfaceIndices.emplace_back(3);
					SurfaceIndices.emplace_back(3); SurfaceIndices.emplace_back(8); SurfaceIndices.emplace_back(4);
					SurfaceIndices.emplace_back(4); SurfaceIndices.emplace_back(8); SurfaceIndices.emplace_back(5);
					SurfaceIndices.emplace_back(5); SurfaceIndices.emplace_back(8); SurfaceIndices.emplace_back(6);
					SurfaceIndices.emplace_back(6); SurfaceIndices.emplace_back(8); SurfaceIndices.emplace_back(7);
					SurfaceIndices.emplace_back(7); SurfaceIndices.emplace_back(8); SurfaceIndices.emplace_back(0);

					End();

				}

				// ---------------------------------------------------------------
				// constructors / destructors

				TexturedCone8()
				{
				}

				~TexturedCone8()
				{
				}

		};

		/////////////////////////////////////////////////////////////////
		// textured quad fan mesh

		class TexturedCone16 : public vml::overlays::EffectOverlay
		{
			private:
				
			public:

				// ---------------------------------------------------------------
				// 16 vertices

				void Create(const std::string &resourcefilename, const std::string &texturename)
				{

					Begin(resourcefilename, texturename);

					AddVertex(glm::vec3( 0.833086, -0.119061,  0.552840), glm::vec3( 0.830512, 0.439406,  0.342305), glm::vec2(0.076205, 0.783170));
					AddVertex(glm::vec3( 0.557993, -0.119767,  0.829542), glm::vec3( 0.346005, 0.438206,  0.829612), glm::vec2(0.216829, 0.923795));
					AddVertex(glm::vec3( 0.197950, -0.120149,  0.979908), glm::vec3( 0.002600, 0.437989,  0.898977), glm::vec2(0.400563, 0.999900));
					AddVertex(glm::vec3(-0.192228, -0.120151,  0.981047), glm::vec3(-0.341201, 0.438201,  0.831602), glm::vec2(0.599436, 0.999900));
					AddVertex(glm::vec3(-0.553143, -0.119771,  0.832784), glm::vec3(-0.633020, 0.438714,  0.637820), glm::vec2(0.783170, 0.923795));
					AddVertex(glm::vec3(-0.829846, -0.119068,  0.557692), glm::vec3(-0.828515, 0.439408,  0.347106), glm::vec2(0.923795, 0.783171));
					AddVertex(glm::vec3(-0.980212, -0.118149,  0.197650), glm::vec3(-0.897835, 0.440317,  0.003700), glm::vec2(0.999900, 0.599436));
					AddVertex(glm::vec3(-0.981351, -0.117153, -0.192527), glm::vec3(-0.830505, 0.441203, -0.340002), glm::vec2(0.999900, 0.400564));
					AddVertex(glm::vec3(-0.833088, -0.116233, -0.553440), glm::vec3(-0.636713, 0.441909, -0.631913), glm::vec2(0.923795, 0.216830));
					AddVertex(glm::vec3(-0.557995, -0.115528, -0.830142), glm::vec3(-0.345996, 0.442395, -0.827390), glm::vec2(0.783171, 0.076205));
					AddVertex(glm::vec3(-0.197952, -0.115145, -0.980509), glm::vec3(-0.002600, 0.442606, -0.896712), glm::vec2(0.599436, 0.000100));
					AddVertex(glm::vec3( 0.192227, -0.115143, -0.981647), glm::vec3( 0.341193, 0.442391, -0.829384), glm::vec2(0.400564, 0.000100));
					AddVertex(glm::vec3( 0.553141, -0.115523, -0.833384), glm::vec3( 0.633015, 0.441911, -0.635615), glm::vec2(0.216829, 0.076205));
					AddVertex(glm::vec3( 0.829845, -0.116226, -0.558292), glm::vec3( 0.828489, 0.441194, -0.344896), glm::vec2(0.076205, 0.216829));
					AddVertex(glm::vec3( 0.980211, -0.117145, -0.198250), glm::vec3( 0.897840, 0.440320, -0.001500), glm::vec2(0.000100, 0.400564));
					AddVertex(glm::vec3( 0.981350, -0.118141,  0.191928), glm::vec3( 0.830512, 0.439406,  0.342305), glm::vec2(0.000100, 0.599436));
					AddVertex(glm::vec3( 0.000006,  1.882346,  0.004804), glm::vec3( 0.830512, 0.439406,  0.342305), glm::vec2(0.500000, 0.500000));

					SurfaceIndices.emplace_back(0); SurfaceIndices.emplace_back(16); SurfaceIndices.emplace_back(1);
					SurfaceIndices.emplace_back(1); SurfaceIndices.emplace_back(16); SurfaceIndices.emplace_back(2);
					SurfaceIndices.emplace_back(2); SurfaceIndices.emplace_back(16); SurfaceIndices.emplace_back(3);
					SurfaceIndices.emplace_back(3); SurfaceIndices.emplace_back(16); SurfaceIndices.emplace_back(4);
					SurfaceIndices.emplace_back(4); SurfaceIndices.emplace_back(16); SurfaceIndices.emplace_back(5);
					SurfaceIndices.emplace_back(5); SurfaceIndices.emplace_back(16); SurfaceIndices.emplace_back(6);
					SurfaceIndices.emplace_back(6); SurfaceIndices.emplace_back(16); SurfaceIndices.emplace_back(7);
					SurfaceIndices.emplace_back(7); SurfaceIndices.emplace_back(16); SurfaceIndices.emplace_back(8);
					SurfaceIndices.emplace_back(8); SurfaceIndices.emplace_back(16); SurfaceIndices.emplace_back(9);
					SurfaceIndices.emplace_back(9); SurfaceIndices.emplace_back(16); SurfaceIndices.emplace_back(10);
					SurfaceIndices.emplace_back(10); SurfaceIndices.emplace_back(16); SurfaceIndices.emplace_back(11);
					SurfaceIndices.emplace_back(11); SurfaceIndices.emplace_back(16); SurfaceIndices.emplace_back(12);
					SurfaceIndices.emplace_back(12); SurfaceIndices.emplace_back(16); SurfaceIndices.emplace_back(13);
					SurfaceIndices.emplace_back(13); SurfaceIndices.emplace_back(16); SurfaceIndices.emplace_back(14);
					SurfaceIndices.emplace_back(14); SurfaceIndices.emplace_back(16); SurfaceIndices.emplace_back(15);
					SurfaceIndices.emplace_back(15); SurfaceIndices.emplace_back(16); SurfaceIndices.emplace_back(0);

					End();

				}

				// ---------------------------------------------------------------
				// constructors / destructors

				TexturedCone16()
				{
				}

				~TexturedCone16()
				{
				}

		};


		/////////////////////////////////////////////////////////////////
		// textured quad fan mesh

		class TexturedCone32 : public vml::overlays::EffectOverlay
		{
			private:

			public:

				// ---------------------------------------------------------------
				// 32 vertices

				void Create(const std::string &resourcefilename, const std::string &texturename)
				{

					Begin(resourcefilename, texturename);
									
					AddVertex(glm::vec3(0.957071, -0.060606, -0.289853), glm::vec3(0.827301, 0.445501, -0.342201), glm::vec2(0.019311, 0.354184));
					AddVertex(glm::vec3(0.995229, -0.060606, -0.097568), glm::vec3(0.895285, 0.445493, 0.000400), glm::vec2(0.000100, 0.450764));
					AddVertex(glm::vec3(0.995140, -0.060606, 0.098466), glm::vec3(0.877994, 0.445497, 0.175099), glm::vec2(0.000100, 0.549236));
					AddVertex(glm::vec3(0.956809, -0.060606, 0.290716), glm::vec3(0.826980, 0.445489, 0.342992), glm::vec2(0.019311, 0.645815));
					AddVertex(glm::vec3(0.881709, -0.060606, 0.471794), glm::vec3(0.744197, 0.445498, 0.497698), glm::vec2(0.056994, 0.736791));
					AddVertex(glm::vec3(0.772724, -0.060606, 0.634742), glm::vec3(0.632808, 0.445505, 0.633308), glm::vec2(0.111702, 0.818668));
					AddVertex(glm::vec3(0.634045, -0.060606, 0.773297), glm::vec3(0.497098, 0.445498, 0.744597), glm::vec2(0.181332, 0.888298));
					AddVertex(glm::vec3(0.470999, -0.060606, 0.882134), glm::vec3(0.342201, 0.445501, 0.827301), glm::vec2(0.263209, 0.943006));
					AddVertex(glm::vec3(0.289853, -0.060606, 0.957071), glm::vec3(0.174292, 0.445481, 0.878162), glm::vec2(0.354185, 0.980689));
					AddVertex(glm::vec3(0.097568, -0.060606, 0.995229), glm::vec3(-0.000400, 0.445493, 0.895285), glm::vec2(0.450764, 0.999900));
					AddVertex(glm::vec3(-0.098466, -0.060606, 0.995140), glm::vec3(-0.175099, 0.445497, 0.877994), glm::vec2(0.549236, 0.999900));
					AddVertex(glm::vec3(-0.290716, -0.060606, 0.956809), glm::vec3(-0.342992, 0.445489, 0.826980), glm::vec2(0.645816, 0.980689));
					AddVertex(glm::vec3(-0.471794, -0.060606, 0.881709), glm::vec3(-0.497698, 0.445498, 0.744197), glm::vec2(0.736792, 0.943005));
					AddVertex(glm::vec3(-0.634742, -0.060606, 0.772724), glm::vec3(-0.633308, 0.445506, 0.632808), glm::vec2(0.818668, 0.888297));
					AddVertex(glm::vec3(-0.773297, -0.060606, 0.634044), glm::vec3(-0.744597, 0.445498, 0.497098), glm::vec2(0.888298, 0.818668));
					AddVertex(glm::vec3(-0.882134, -0.060606, 0.470999), glm::vec3(-0.827301, 0.445501, 0.342201), glm::vec2(0.943006, 0.736791));
					AddVertex(glm::vec3(-0.957071, -0.060606, 0.289853), glm::vec3(-0.878162, 0.445481, 0.174292), glm::vec2(0.980689, 0.645815));
					AddVertex(glm::vec3(-0.995229, -0.060606, 0.097568), glm::vec3(-0.895285, 0.445493, -0.000400), glm::vec2(0.999900, 0.549236));
					AddVertex(glm::vec3(-0.995140, -0.060606, -0.098466), glm::vec3(-0.877994, 0.445497, -0.175099), glm::vec2(0.999900, 0.450764));
					AddVertex(glm::vec3(-0.956809, -0.060606, -0.290717), glm::vec3(-0.826980, 0.445489, -0.342992), glm::vec2(0.980689, 0.354184));
					AddVertex(glm::vec3(-0.881708, -0.060606, -0.471795), glm::vec3(-0.744197, 0.445498, -0.497698), glm::vec2(0.943006, 0.263209));
					AddVertex(glm::vec3(-0.772724, -0.060606, -0.634742), glm::vec3(-0.632768, 0.445477, -0.633368), glm::vec2(0.888298, 0.181333));
					AddVertex(glm::vec3(-0.634044, -0.060606, -0.773297), glm::vec3(-0.497098, 0.445498, -0.744597), glm::vec2(0.818668, 0.111702));
					AddVertex(glm::vec3(-0.470998, -0.060606, -0.882134), glm::vec3(-0.342201, 0.445501, -0.827301), glm::vec2(0.736792, 0.056994));
					AddVertex(glm::vec3(-0.289852, -0.060606, -0.957071), glm::vec3(-0.174292, 0.445481, -0.878162), glm::vec2(0.645816, 0.019311));
					AddVertex(glm::vec3(-0.097567, -0.060606, -0.995229), glm::vec3(0.000400, 0.445493, -0.895285), glm::vec2(0.549236, 0.000100));
					AddVertex(glm::vec3(0.098467, -0.060606, -0.995140), glm::vec3(0.175099, 0.445497, -0.877994), glm::vec2(0.450764, 0.000100));
					AddVertex(glm::vec3(0.290717, -0.060606, -0.956809), glm::vec3(0.342992, 0.445489, -0.826980), glm::vec2(0.354185, 0.019311));
					AddVertex(glm::vec3(0.471796, -0.060606, -0.881708), glm::vec3(0.497698, 0.445498, -0.744197), glm::vec2(0.263208, 0.056994));
					AddVertex(glm::vec3(0.634743, -0.060606, -0.772723), glm::vec3(0.633368, 0.445477, -0.632768), glm::vec2(0.181332, 0.111702));
					AddVertex(glm::vec3(0.773297, -0.060606, -0.634043), glm::vec3(0.744597, 0.445498, -0.497098), glm::vec2(0.111702, 0.181332));
					AddVertex(glm::vec3(0.882134, -0.060606, -0.470998), glm::vec3(0.827301, 0.445501, -0.342201), glm::vec2(0.056994, 0.263209));
					AddVertex(glm::vec3(-0.000000, 1.939394, -0.000000), glm::vec3(0.827301, 0.445501, -0.342201), glm::vec2(0.500000, 0.500000));
				
					SurfaceIndices.emplace_back(0); SurfaceIndices.emplace_back(32); SurfaceIndices.emplace_back(1);
					SurfaceIndices.emplace_back(1); SurfaceIndices.emplace_back(32); SurfaceIndices.emplace_back(2);
					SurfaceIndices.emplace_back(2); SurfaceIndices.emplace_back(32); SurfaceIndices.emplace_back(3);
					SurfaceIndices.emplace_back(3); SurfaceIndices.emplace_back(32); SurfaceIndices.emplace_back(4);
					SurfaceIndices.emplace_back(4); SurfaceIndices.emplace_back(32); SurfaceIndices.emplace_back(5);
					SurfaceIndices.emplace_back(5); SurfaceIndices.emplace_back(32); SurfaceIndices.emplace_back(6);
					SurfaceIndices.emplace_back(6); SurfaceIndices.emplace_back(32); SurfaceIndices.emplace_back(7);
					SurfaceIndices.emplace_back(7); SurfaceIndices.emplace_back(32); SurfaceIndices.emplace_back(8);
					SurfaceIndices.emplace_back(8); SurfaceIndices.emplace_back(32); SurfaceIndices.emplace_back(9);
					SurfaceIndices.emplace_back(9); SurfaceIndices.emplace_back(32); SurfaceIndices.emplace_back(10);
					SurfaceIndices.emplace_back(10); SurfaceIndices.emplace_back(32); SurfaceIndices.emplace_back(11);
					SurfaceIndices.emplace_back(11); SurfaceIndices.emplace_back(32); SurfaceIndices.emplace_back(12);
					SurfaceIndices.emplace_back(12); SurfaceIndices.emplace_back(32); SurfaceIndices.emplace_back(13);
					SurfaceIndices.emplace_back(13); SurfaceIndices.emplace_back(32); SurfaceIndices.emplace_back(14);
					SurfaceIndices.emplace_back(14); SurfaceIndices.emplace_back(32); SurfaceIndices.emplace_back(15);
					SurfaceIndices.emplace_back(15); SurfaceIndices.emplace_back(32); SurfaceIndices.emplace_back(16);
					SurfaceIndices.emplace_back(16); SurfaceIndices.emplace_back(32); SurfaceIndices.emplace_back(17);
					SurfaceIndices.emplace_back(17); SurfaceIndices.emplace_back(32); SurfaceIndices.emplace_back(18);
					SurfaceIndices.emplace_back(18); SurfaceIndices.emplace_back(32); SurfaceIndices.emplace_back(19);
					SurfaceIndices.emplace_back(19); SurfaceIndices.emplace_back(32); SurfaceIndices.emplace_back(20);
					SurfaceIndices.emplace_back(20); SurfaceIndices.emplace_back(32); SurfaceIndices.emplace_back(21);
					SurfaceIndices.emplace_back(21); SurfaceIndices.emplace_back(32); SurfaceIndices.emplace_back(22);
					SurfaceIndices.emplace_back(22); SurfaceIndices.emplace_back(32); SurfaceIndices.emplace_back(23);
					SurfaceIndices.emplace_back(23); SurfaceIndices.emplace_back(32); SurfaceIndices.emplace_back(24);
					SurfaceIndices.emplace_back(24); SurfaceIndices.emplace_back(32); SurfaceIndices.emplace_back(25);
					SurfaceIndices.emplace_back(25); SurfaceIndices.emplace_back(32); SurfaceIndices.emplace_back(26);
					SurfaceIndices.emplace_back(26); SurfaceIndices.emplace_back(32); SurfaceIndices.emplace_back(27);
					SurfaceIndices.emplace_back(27); SurfaceIndices.emplace_back(32); SurfaceIndices.emplace_back(28);
					SurfaceIndices.emplace_back(28); SurfaceIndices.emplace_back(32); SurfaceIndices.emplace_back(29);
					SurfaceIndices.emplace_back(29); SurfaceIndices.emplace_back(32); SurfaceIndices.emplace_back(30);
					SurfaceIndices.emplace_back(30); SurfaceIndices.emplace_back(32); SurfaceIndices.emplace_back(31);
					SurfaceIndices.emplace_back(31); SurfaceIndices.emplace_back(32); SurfaceIndices.emplace_back(0);

					End();

				}

				// ---------------------------------------------------------------
				// constructors / destructors

				TexturedCone32()
				{
				}

				~TexturedCone32()
				{
				}

		};

		/////////////////////////////////////////////////////////////////
		// mesh class

		class TexturedQuad : public vml::overlays::EffectOverlay
		{
			private:

			public:

				// ---------------------------------------------------------------
				//

				void Create(const std::string &resourcefilename, const std::string &texturename)
				{

					Begin(resourcefilename, texturename);

					glm::vec3 p1(-0.5, 0, 0.5);
					glm::vec3 p2(0.5, 0, 0.5);
					glm::vec3 p3(0.5, 0, -0.5);
					glm::vec3 p4(-0.5, 0, -0.5);

					glm::vec3 nr1 = glm::vec3(0, 1, 0);
					glm::vec3 nr2 = glm::vec3(0, 1, 0);
					glm::vec3 nr3 = glm::vec3(0, 1, 0);
					glm::vec3 nr4 = glm::vec3(0, 1, 0);

					glm::vec2 uv1 = glm::vec2(1, 1);
					glm::vec2 uv2 = glm::vec2(0, 1);
					glm::vec2 uv3 = glm::vec2(0, 0);
					glm::vec2 uv4 = glm::vec2(1, 0);

					AddVertex(p1, nr1, uv1);
					AddVertex(p2, nr2, uv2);
					AddVertex(p3, nr3, uv3);
					AddVertex(p4, nr4, uv4);

					SurfaceIndices.emplace_back(0);
					SurfaceIndices.emplace_back(1);
					SurfaceIndices.emplace_back(2);
					SurfaceIndices.emplace_back(0);
					SurfaceIndices.emplace_back(2);
					SurfaceIndices.emplace_back(3);

					End();

				}

				// ---------------------------------------------------------------
				// constructors / destructors

				TexturedQuad()
				{
				}

				~TexturedQuad()
				{
				}

		};

		/////////////////////////////////////////////////////////////////
		// mesh class

		class TexturedTriangle : public vml::overlays::EffectOverlay
		{
			private:

			public:

				// ---------------------------------------------------------------
				//

				void Create(const std::string &resourcefilename, const std::string &texturename)
				{

					Begin(resourcefilename, texturename);

					glm::vec3 p1(-0.5, 0,  0.5);
					glm::vec3 p2( 0.5, 0,  0.0);
					glm::vec3 p3( 0.5, 0,  0.0);
					glm::vec3 p4(-0.5, 0, -0.5);

					glm::vec3 nr1 = glm::vec3(0, 1, 0);
					glm::vec3 nr2 = glm::vec3(0, 1, 0);
					glm::vec3 nr3 = glm::vec3(0, 1, 0);
					glm::vec3 nr4 = glm::vec3(0, 1, 0);

					glm::vec2 uv4 = glm::vec2(1, 1);
					glm::vec2 uv1 = glm::vec2(0, 1);
					glm::vec2 uv2 = glm::vec2(0, 1);
					glm::vec2 uv3 = glm::vec2(1, 0);

					AddVertex(p1, nr1, uv1);
					AddVertex(p2, nr2, uv2);
					AddVertex(p3, nr3, uv3);
					AddVertex(p4, nr4, uv4);

					SurfaceIndices.emplace_back(0);
					SurfaceIndices.emplace_back(1);
					SurfaceIndices.emplace_back(2);
					SurfaceIndices.emplace_back(0);
					SurfaceIndices.emplace_back(2);
					SurfaceIndices.emplace_back(3);

					End();

				}

				// ---------------------------------------------------------------
				// constructors / destructors

				TexturedTriangle()
				{
				}

				~TexturedTriangle()
				{
				}

		};

	}	// end of overlays namespace

}	// end of vml namespace