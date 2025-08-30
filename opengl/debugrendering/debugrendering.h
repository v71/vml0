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

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

namespace vml
{
	namespace debugrendering
	{
		// POD vertex struct  this layout maps directly to the shaders
		// don't try to change order!

		typedef	struct AlignedVertexDataStruct
		{
			GLfloat Pos[4];				// homogeneous point coordinates									 
			GLfloat Normal[3];			// normal coordinates												 
			GLfloat UV[2];				// texture coordinates												 
			GLfloat Color[4];			// color coordiantes ( rgba )										 
			GLubyte Padding[12];		// Pads the struct out to 64 bytes for performance increase
		} Vertex3d;

	}
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include<vml\opengl\debugrendering\cube.h>
#include<vml\opengl\debugrendering\sphere.h>
#include<vml\opengl\debugrendering\pyramid.h>
#include<vml\opengl\debugrendering\segment.h>
#include<vml\opengl\debugrendering\singlepoint.h>
#include<vml\opengl\debugrendering\checkeredplane.h>
#include<vml\opengl\debugrendering\triangle.h>
#include<vml\opengl\debugrendering\quad.h>
#include<vml\opengl\debugrendering\texturedquad.h>
#include<vml\opengl\debugrendering\billboard.h>

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

namespace vml
{
	/////////////////////////////////////////////////
	// debug rendering class
	
	class CDebugRender
	{
		private:

			vml::debugrendering::Pyramid		 *Pyramid;
			vml::debugrendering::Sphere			 *Sphere;
			vml::debugrendering::SolidCube		 *Cube;
			vml::debugrendering::WireCube		 *WireCube;
			vml::debugrendering::CheckeredPlane  *CheckeredPlaneMesh;
			vml::debugrendering::Segment		 *SegmentMesh;
			vml::debugrendering::SinglePoint	 *SinglePointMesh;
			vml::debugrendering::Triangle		 *TriangleMesh;
			vml::debugrendering::Quad			 *QuadMesh;
			vml::debugrendering::TexturedQuad	 *TexturedQuadMesh;
			vml::debugrendering::BillBoard		 *BillBoardMesh;

		public:

			GLint PbrLightPositionsLocation[32];
			GLint PbrLightTypeLocation[32];
			GLint PbrLightColorsLocation[32];
			GLint PbrLightCountLocation;

			// texture used for gizmos

			vml::textures::Texture *Texture;
			vml::textures::Texture *PointLightTexture;

			// -----------------------------------------------------------------------------------
			// material

			vml::glmaterials::GlMaterial *DebugMaterial;

			// -----------------------------------------------------------------------------------
			// data structs

			glm::vec4 ClearColor;			// background color
			glm::vec4 WireFrameColor;		// color for wireframe rendering

			// -----------------------------------------------------------------------------------
			// directional light

			vml::lighttype::DirectionalLight DirectionalLight;

			// -----------------------------------------------------------------------------------
			// point light

			vml::lighttype::PointLight PointLight;

			// -----------------------------------------------------------------------------------
			// lights

			glm::vec3 LightPositionsTransformed[32];
			glm::vec3 PbrLightPositions[32];
			int		  PbrLightType[32];
			glm::vec3 PbrLightColors[32];
			float	  PbrLightPower[32];
			int		  PbrLights;

			// -----------------------------------------------------------------------------------
			// ligth types

			static const unsigned int NO_LIGHT					 = 0;
			static const unsigned int DIRECTIONAL_LIGHT			 = 1;
			static const unsigned int POINT_LIGHT				 = 2;
			static const unsigned int TEXTURED_NO_LIGHT			 = 3;
			static const unsigned int TEXTURED_DIRECTIONAL_LIGHT = 4;

			// -----------------------------------------------------------------------------------
			// triangle drawing

			void DrawTriangle(vml::views::View *view,
							  const glm::vec3 &p1, const glm::vec3 &p2, const glm::vec3 &p3,
							  const glm::vec4 &col)
			{
				if (view == nullptr)
					vml::os::Error("DebugRender : Null view matrix for triangle debug rendering");
				TriangleMesh->Draw(p1, p2, p3, col, view);
			}

			// -----------------------------------------------------------------------------------

			void DrawWireTriangle(vml::views::View *view,
								  const glm::vec3 &p1, const glm::vec3 &p2, const glm::vec3 &p3,
								  const glm::vec4 &col)
			{
				if (view == nullptr)
					vml::os::Error("DebugRender : Null view matrix for triangle debug rendering");
				TriangleMesh->DrawWire(p1, p2, p3, col, view);
			}

			// -----------------------------------------------------------------------------------

			void DrawTriangle(vml::views::View *view,
							  const glm::vec3 &p1, const glm::vec3 &p2, const glm::vec3 &p3,
							  const glm::vec4 &c1, const glm::vec4 &c2, const glm::vec4 &c3)
			{
				if (view == nullptr)
					vml::os::Error("DebugRender : Null view matrix for triangle debug rendering");
				TriangleMesh->Draw(p1, p2, p3, c1, c2,c3,view);
			}

			// -----------------------------------------------------------------------------------

			void DrawTexturedTriangle(vml::views::View *view,
									  const glm::vec3 &p1, const glm::vec3 &p2, const glm::vec3 &p3,
									  const glm::vec2 &uv1, const glm::vec2 &uv2, const glm::vec2 &uv3,
									  const GLuint textureid)
			{
				if (view == nullptr)
					vml::os::Error("DebugRender : Null view matrix for triangle debug rendering");
				TriangleMesh->DrawTextured(p1, p2, p3, uv1, uv2, uv3, textureid,view);
			}

			// -----------------------------------------------------------------------------------
			// oriented bounding box drawing
			
			void DrawAOBBox(vml::views::View *view,
							vml::models::Model3d *model,
							const glm::vec4 &col,
							bool drawpoints = true)
			{
				if ( view==nullptr ) 
					vml::os::Error("DebugRender : Null mview atrix for oriented bounding box debug rendering");
				if ( model==nullptr ) 
					vml::os::Error("DebugRender : Null model pointer for bounding box rendering");
				const glm::vec3 *boundingbox=model->GetOrientedBoundingBox();
				WireCube->Draw(boundingbox[0], boundingbox[1], boundingbox[2], boundingbox[3],
							   boundingbox[4], boundingbox[5], boundingbox[7], boundingbox[6],
							   col, view, drawpoints);
			}

			// -----------------------------------------------------------------------------------
			// draw an object 's bounding box

			void DrawAOBBox(vml::views::View *view,
							vml::objects::Object3d *object,
							const glm::vec4 &col,
							bool drawpoints = true)
			{
				if (view == nullptr)
					vml::os::Error("DebugRender : Null view  matrix cam for oriented bounding box debug rendering");
				if (object == nullptr)
					vml::os::Error("DebugRender : Null object pointer for oriented bounding box rendering");
				const glm::vec3 *boundingbox = object->GetOrientedBoundingBox();
				WireCube->Draw(boundingbox[0], boundingbox[1], boundingbox[2], boundingbox[3],
						   boundingbox[4], boundingbox[5], boundingbox[7], boundingbox[6],
								   col, view, drawpoints);
			}
			
			void DrawAOBBox(vml::views::View *view,
							const glm::vec3 &b0, const glm::vec3 &b1, const glm::vec3 &b2, const glm::vec3 &b3,
							const glm::vec3 &b4, const glm::vec3 &b5, const glm::vec3 &b6, const glm::vec3 &b7,
							const glm::vec4 &col,
							bool drawpoints = true)
			{
				if (view == nullptr)
					vml::os::Error("DebugRender : Null view  matrix for bounding box debug rendering");
				WireCube->Draw(b0, b1, b2, b3, b4, b5, b6, b7, col, view, drawpoints);
			}
			
			// -----------------------------------------------------------------------------------
			// draw axis aligned bounding box

			void DrawAABBox(vml::views::View *view,
							vml::models::Model3d *model,
							const glm::vec4 &col,
							bool drawpoints = true)
			{
				if ( view==nullptr ) 
					vml::os::Error("DebugRender : Null view matrix for bounding box debug rendering");
				if ( model==nullptr ) 
					vml::os::Error("DebugRender : Null model pointer for bounding box rendering");
				const glm::vec3 *boundingbox=model->GetAlignedBoundingBox();
				WireCube->Draw(boundingbox[0], boundingbox[7], col, view, drawpoints);
			}
			
			// -----------------------------------------------------------------------------------
			// draw an object 's bounding box

			void DrawAABBox(vml::views::View *view, 
							vml::objects::Object3d *object,
							const glm::vec4 &col,
							bool drawpoints = true)
			{
				if (view == nullptr)
					vml::os::Error("DebugRender : Null view  matrix cam for bounding box debug rendering");
				if (object == nullptr)
					vml::os::Error("DebugRender : Null object pointer for bounding box rendering");
				const glm::vec3 *boundingbox=object->GetAlignedBoundingBox();
				WireCube->Draw(boundingbox[0],boundingbox[7],col, view, drawpoints);
			}
	
			// -----------------------------------------------------------------------------------
			// axis aligned bounding box drawing
							 
			void DrawAABBox(vml::views::View *view,
							const glm::vec3 &bmin, const glm::vec3 &bmax,
				            const glm::vec4 &col,
							bool drawpoints=true)
			{
				if (view == nullptr)
					vml::os::Error("DebugRender : Null view  matrix for bounding box debug rendering");
				WireCube->Draw(bmin, bmax, col, view, drawpoints);
			}

			// -----------------------------------------------------------------------------------
			// simple quad

			void DrawQuad(vml::views::View *view,
						 const glm::vec3 &p0, const glm::vec3 &p1,const glm::vec3 &p2, const glm::vec3 &p3,
						 const glm::vec4 &col)
			{
				if ( view==nullptr ) 
					vml::os::Error("DebugRender : Null view  matrix for quad debug rendering");
				QuadMesh->Draw(p0, p1, p2, p3, col, view);
			}

			// -----------------------------------------------------------------------------------

			void DrawQuad(vml::views::View *view,
						  const glm::vec3 &p0, const glm::vec3 &p1, const glm::vec3 &p2, const glm::vec3 &p3,
						  const glm::vec4 &c0, const glm::vec4 &c1, const glm::vec4 &c2, const glm::vec4 &c3)
			{
				if (view == nullptr)
					vml::os::Error("DebugRender : Null view  matrix for quad debug rendering");
				QuadMesh->Draw(p0, p1, p2, p3, c0,c1,c2,c3, view);
			}

			// -----------------------------------------------------------------------------------
			// simple textured quad
			
			void DrawTexturedQuad(vml::views::View *view,
							      const glm::vec3 &p0, const glm::vec3 &p1, const glm::vec3 &p2, const glm::vec3 &p3,const GLuint textureid)
			{
				if (view == nullptr)
					vml::os::Error("DebugRender : Null view matrix for textured quad debug rendering");
				TexturedQuadMesh->Draw(p3, p2, p1, p0, textureid, view);
			}

			// -----------------------------------------------------------------------------------

			void DrawTexturedQuad(vml::views::View *view,
								  const glm::vec3 &p0, const glm::vec3 &delta, const GLuint textureid)
			{
				if (view == nullptr)
					vml::os::Error("DebugRender : Null view matrix for textured quad debug rendering");
				glm::vec3 p1(p0.x + delta.x, p0.y, p0.z);
				glm::vec3 p2(p0.x + delta.x, p0.y + delta.y, p0.z);
				glm::vec3 p3(p0.x, p0.y + delta.y, p0.z);
				TexturedQuadMesh->Draw(p3, p2, p1, p0, textureid, view);
			}

			// -----------------------------------------------------------------------------------
			// simple textured quad

			void DrawTexturedQuadOrtho(vml::views::View *view,
									   const glm::vec3 &p0, const glm::vec3 &p1, const glm::vec3 &p2, const glm::vec3 &p3, const GLuint textureid)
			{
				if (view == nullptr)
					vml::os::Error("DebugRender : Null view matrix for textured quad debug rendering");
				TexturedQuadMesh->DrawOrtho(p3, p2, p1, p0, textureid, view);
			}

			// -----------------------------------------------------------------------------------

			void DrawTexturedQuadOrtho(vml::views::View *view,
									   const GLuint textureid, const glm::vec3 &p0, const glm::vec3 &delta)
			{
				if (view == nullptr)
					vml::os::Error("DebugRender : Null view matrix for textured quad debug rendering");
				glm::vec3 p1(p0.x + delta.x, p0.y, p0.z);
				glm::vec3 p2(p0.x + delta.x, p0.y + delta.y, p0.z);
				glm::vec3 p3(p0.x, p0.y + delta.y, p0.z);
				TexturedQuadMesh->DrawOrtho(p3, p2, p1, p0,textureid, view);
			}

			// -----------------------------------------------------------------------------------

			void DrawTexturedQuadOrtho(vml::views::View *view,
									   vml::textures::Texture *texture, const glm::vec3 &p0, const glm::vec3 &delta)
			{
				if (view == nullptr)
					vml::os::Error("DebugRender : Null view matrix for textured quad debug rendering");
				if (texture == nullptr)
					vml::os::Error("DebugRender : Null texture for textured quad debug rendering");
				glm::vec3 p1(p0.x + delta.x, p0.y, p0.z);
				glm::vec3 p2(p0.x + delta.x, p0.y + delta.y, p0.z);
				glm::vec3 p3(p0.x, p0.y + delta.y, p0.z);
				TexturedQuadMesh->DrawOrtho(p3, p2, p1, p0, texture->GetID(),view);
			}

			// -----------------------------------------------------------------------------------

			void DrawTexturedQuadOrtho(vml::views::View *view,
									   vml::textures::Texture *texture, const glm::vec3 &p0)
			{
				if (view == nullptr)
					vml::os::Error("DebugRender : Null view matrix for textured quad debug rendering");
				if (texture == nullptr)
					vml::os::Error("DebugRender : Null texture for textured quad debug rendering");
				glm::vec3 delta(texture->GetWidth(), texture->GetHeight(), 0);
				glm::vec3 p1(p0.x + delta.x, p0.y, p0.z);
				glm::vec3 p2(p0.x + delta.x, p0.y + delta.y, p0.z);
				glm::vec3 p3(p0.x, p0.y + delta.y, p0.z);
				TexturedQuadMesh->DrawOrtho(p3, p2, p1, p0, texture->GetID(), view);
			}

			// -----------------------------------------------------------------------------------
			// simple textured quad

			void DrawBillboard(vml::views::View *view,
							   float scale,
							   const glm::vec3 &center)
			{
				if (view == nullptr)
					vml::os::Error("DebugRender : Null matrix cam for bounding box debug rendering");
				BillBoardMesh->Draw(scale, center, Texture->GetID(), view);
			}
			
			void DrawPointLight(vml::views::View *view,
							    const glm::vec3 &p0)
			{
				if (view == nullptr)
					vml::os::Error("DebugRender : Null matrix cam for bounding box debug rendering");
				float scale = 10;
				BillBoardMesh->Draw(scale, p0, PointLightTexture->GetID(), view);
			}

			// -----------------------------------------------------------------------------------
			// simple textured quad

			void DrawCheckeredQuad(vml::views::View *view,
								   float scale, const glm::vec3 &center, unsigned int n, const glm::vec4& c1, const glm::vec4& c2, int mode)
			{
				switch (mode)
				{
					case NO_LIGHT:	        CheckeredPlaneMesh->Draw(scale, center, n, c1, c2, view); break;
					case POINT_LIGHT:       CheckeredPlaneMesh->DrawPointLit(scale, center, n, c1, c2, view, &PointLight); break;
					case DIRECTIONAL_LIGHT: CheckeredPlaneMesh->DrawDirectionalLit(scale, center, n, c1, c2, view, &DirectionalLight);  break;
					default:                
						vml::os::Error("DebugRender : Checkered plane : use NO_LIGHT, POINT_LIGHT, DIRECTIONAL_LIGHT options");
					break;
				}
			}

			// -----------------------------------------------------------------------------------
			// line drawing

			void DrawLine(vml::views::View *view, 
						  const glm::vec3 &p1, const glm::vec3 &p2,
						  const glm::vec4 &col1, const glm::vec4 &col2,
				          bool drawpoints = true)
			{
				if ( view==nullptr ) 
					vml::os::Error("DebugRender : Null view matrix for line debug rendering");
				SegmentMesh->Draw(p1, p2, col1, col2,view, drawpoints);
			}

			// -----------------------------------------------------------------------------------
			// line drawing


			void DrawPoint(vml::views::View *view,
						   const glm::vec3 &p,
						   const glm::vec4 &col)
			{
				if ( view==nullptr ) 
					vml::os::Error("DebugRender : Null view matrix for point debug rendering");
				SinglePointMesh->Draw(p, col, view);
			}

			// -----------------------------------------------------------------------------------
			// draw bounding sphere for model's object

			void DrawSphere(vml::views::View *view,
							vml::models::Model3d *model,
				            const glm::vec4 &col)
			{
				if ( view==nullptr ) 
					vml::os::Error("DebugRender : Null matrix view for sphere rendering");
				if ( model==nullptr ) 
					vml::os::Error("DebugRender : Null model pointer for sphere rendering");
				
				glm::mat4 m=model->GetM();
				
				float *mptr=glm::value_ptr( m );

				float ParentScale[3],Invparentscale[3];

				float radius=model->GetRadius()*2;
				
				ParentScale[0]=model->GetScaling().x;
				ParentScale[1]=model->GetScaling().y;
				ParentScale[2]=model->GetScaling().z;

				Invparentscale[0]=radius/ParentScale[0];
				Invparentscale[1]=radius/ParentScale[1];
				Invparentscale[2]=radius/ParentScale[2];
				
				// scale parent matrix
					
				mptr[ 0]*=Invparentscale[0];
				mptr[ 1]*=Invparentscale[0];
				mptr[ 2]*=Invparentscale[0];
				mptr[ 4]*=Invparentscale[1];
				mptr[ 5]*=Invparentscale[1];
				mptr[ 6]*=Invparentscale[1];
				mptr[ 8]*=Invparentscale[2];     
				mptr[ 9]*=Invparentscale[2];
				mptr[10]*=Invparentscale[2];
			
				Sphere->Draw(view, view->GetViewProjection() * m, col);

			}

			// -----------------------------------------------------------------------------------
			// draw bounding sphere for model's object

			void DrawSphere(vml::views::View *view, 
							vml::objects::Object3d *object,
							const glm::vec4 &col)
			{
				if ( view==nullptr ) 
					vml::os::Error("DebugRender : Null view matrix for sphere rendering");
				if ( object==nullptr ) 
					vml::os::Error("DebugRender : Null object pointer for sphere rendering");

				vml::models::Model3d *model = object->GetRootModel();

				glm::mat4 m = model->GetM();
				
				float *mptr = glm::value_ptr(m);

				float ParentScale[3], Invparentscale[3];

				float radius = object->GetRadius()*2;

				ParentScale[0] = model->GetScaling().x;
				ParentScale[1] = model->GetScaling().y;
				ParentScale[2] = model->GetScaling().z;

				Invparentscale[0] = radius / ParentScale[0];
				Invparentscale[1] = radius / ParentScale[1];
				Invparentscale[2] = radius / ParentScale[2];

				// scale parent matrix

				mptr[ 0] *= Invparentscale[0];
				mptr[ 1] *= Invparentscale[0];
				mptr[ 2] *= Invparentscale[0];
				mptr[ 4] *= Invparentscale[1];
				mptr[ 5] *= Invparentscale[1];
				mptr[ 6] *= Invparentscale[1];
				mptr[ 8] *= Invparentscale[2];
				mptr[ 9] *= Invparentscale[2];
				mptr[10] *= Invparentscale[2];
				mptr[12] = object->GetBoundingBoxCenter().x;
				mptr[13] = object->GetBoundingBoxCenter().y;
				mptr[14] = object->GetBoundingBoxCenter().z;

				Sphere->Draw(view, view->GetViewProjection() * m, col);

			}

			// -----------------------------------------------------------------------------------
			// draw bounding sphere for model's object
			
			void DrawSphere(vml::views::View *view,
							const glm::vec3 &pos,
							const float radius,
							const glm::vec4 &col)
			{
				if (view == nullptr)
					vml::os::Error("DebugRender : Null view matrix for sphere rendering");
			
				Sphere->Draw(view,pos,radius,col);
			}

			// -----------------------------------------------------------------------------------
			// draw bounding sphere for model's object

			void DrawEllipsoid(vml::views::View *view,
							   vml::models::Model3d *model,
							   const glm::vec3 &eradius,
							   const glm::vec4 &col)
			{
				if (view == nullptr)
					vml::os::Error("DebugRender : Null view matrix for sphere rendering");

				if (model == nullptr)
					vml::os::Error("DebugRender : Null model pointer for sphere rendering");

				glm::mat4 m = model->GetM();

				float *mptr = glm::value_ptr(m);

				float ParentScale[3], Invparentscale[3];

				ParentScale[0] = model->GetScaling().x;
				ParentScale[1] = model->GetScaling().y;
				ParentScale[2] = model->GetScaling().z;

				Invparentscale[0] = 1 / ParentScale[0];
				Invparentscale[1] = 1 / ParentScale[1];
				Invparentscale[2] = 1 / ParentScale[2];

				// scale parent matrix

				mptr[ 0] *= Invparentscale[0] * eradius.x;
				mptr[ 1] *= Invparentscale[0] * eradius.x;
				mptr[ 2] *= Invparentscale[0] * eradius.x;
				mptr[ 4] *= Invparentscale[1] * eradius.y;
				mptr[ 5] *= Invparentscale[1] * eradius.y;
				mptr[ 6] *= Invparentscale[1] * eradius.y;
				mptr[ 8] *= Invparentscale[2] * eradius.z;
				mptr[ 9] *= Invparentscale[2] * eradius.z;
				mptr[10] *= Invparentscale[2] * eradius.z;

				Sphere->Draw(view, view->GetViewProjection() * m, col);

			}

			// -----------------------------------------------------------------------------------
			// draws an elipsoid mesh

			void DrawColliderEllipsoid(vml::views::View *view,
									   vml::geo3d::collisions::EllipsoidCollider *collider)
			{
				Sphere->Draw(view, view->GetViewProjection() * collider->Matrix, vml::colors::Yellow);
			}

			// -----------------------------------------------------------------------------------

			void DrawColliderApproxEllipsoid(vml::views::View *view,
											 vml::geo3d::collisions::ApproximatedEllipsoid *collider)
			{
				for ( size_t i=0; i<collider->GetSurfaceIndicesCount(); ++i)
				{
					glm::ivec3 surface = collider->GetSurfaceIndices(i);
					glm::vec3 p0 = collider->GetPoint(surface.x);
					glm::vec3 p1 = collider->GetPoint(surface.y);
					glm::vec3 p2 = collider->GetPoint(surface.z);
					DrawWireTriangle(view,p0, p1, p2, vml::colors::White);
				}
			}

			// -----------------------------------------------------------------------------------
			// draws a wire mesh
			
			void DrawMeshWire(vml::views::View *view,
							  vml::models::Model3d *model,
						      const glm::vec4 &col)
			{
				if (model == nullptr)
					vml::os::Error("DebugRender : Null mode pointer for mesh wire rendering");
				if (view == nullptr)
					vml::os::Error("DebugRender : Null view matrix for mesh wire rendering");
				
				// draw mesh

				const vml::meshes::Mesh3d *Mesh=model->GetCurrentMesh();

				// Use debug shader

				vml::shaders::GlShaderProgram *shader = vml::ShaderStore->SingleColorShader;

				glUseProgram(shader->GetID());
			
				glUniformMatrix4fv(shader->GetModelViewProjectionMatrixLocation(),1,GL_FALSE,model->GetMVPptr());
				
				glUniform4f(shader->GetColorLocation(), col[0],col[1],col[2],col[3] );
				
				glPolygonMode(GL_FRONT_AND_BACK,GL_LINE);
				glDisable(GL_CULL_FACE);

				glBindVertexArray(Mesh->GetVAOId());

				glDrawElements(
								 GL_TRIANGLES,					// mode
								 Mesh->GetIndicesCount(),		// count
								 GL_UNSIGNED_INT,				// type
								 (void*)0						// element array buffer offset
							  );

				// unbind everything

				glBindVertexArray(0);
				glBindBuffer(GL_ARRAY_BUFFER, 0);
				glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
				glUseProgram(0);
			
			}

			// -----------------------------------------------------------------------------------
			// draws a solid mesh
			
			void DrawMeshPointLight(vml::views::View *view,vml::models::Model3d *model)
			{
				if (model == nullptr)
					vml::os::Error("DebugRender : Null model cam for mesh point light rendering");
				if (view == nullptr)
					vml::os::Error("DebugRender : Null matrix cam for mesh point light rendering");
				
				// get shader

				const vml::shaders::GlShaderProgram *shader = model->GetShader();

				GLuint shaderProgram = shader->GetID();

				glUseProgram(shaderProgram);

				// Setup material parameters

				glUniform4fv(shader->GetMaterialAmbientLocation(), 1, &DebugMaterial->GetAmbient()[0]);
				glUniform4fv(shader->GetMaterialDiffuseLocation(), 1, &DebugMaterial->GetDiffuse()[0]);
				glUniform4fv(shader->GetMaterialSpecularLocation(), 1, &DebugMaterial->GetSpecular()[0]);
				glUniform1f(shader->GetMaterialShininessLocation(), DebugMaterial->GetShininess());

				// set light

				PointLight.CameraSpacePosition = view->GetView()*PointLight.Position;

				glUniform4fv(shader->GetLightAmbientLocation(), 1, &PointLight.Ambient[0]);
				glUniform4fv(shader->GetLightDiffuseLocation(), 1, &PointLight.Diffuse[0]);
				glUniform4fv(shader->GetLightSpecularLocation(), 1, &PointLight.Specular[0]);
				glUniform4fv(shader->GetLightCameraSpaceLocation(), 1, &PointLight.CameraSpacePosition[0]);
				glUniform1f(shader->GetLightPowerLocation(), PointLight.Power);
				glUniform1f(shader->GetLightKqLocation(), PointLight.Kq);

				// set shader locations

				glUniformMatrix4fv(shader->GetViewMatrixLocation(), 1, GL_FALSE, view->GetVptr());
				glUniformMatrix4fv(shader->GetProjectionMatrixLocation(), 1, GL_FALSE, view->GetPptr());
				glUniformMatrix4fv(shader->GetModelMatrixLocation(), 1, GL_FALSE, model->GetMptr());
				glUniformMatrix3fv(shader->GetNormalMatrixLocation(), 1, GL_FALSE, model->GetNVptr());
				glUniformMatrix4fv(shader->GetModelViewMatrixLocation(), 1, GL_FALSE, model->GetMVptr());
				glUniformMatrix4fv(shader->GetModelViewProjectionMatrixLocation(), 1, GL_FALSE, model->GetMVPptr());

				// draw mesh
				
				const vml::meshes::Mesh3d *mesh = model->GetCurrentMesh();

				glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
				glEnable(GL_CULL_FACE);

				glBindVertexArray(mesh->GetVAOId());

				glDrawElements(
									GL_TRIANGLES,				// mode
									mesh->GetIndicesCount(),	// count
									GL_UNSIGNED_INT,			// type
									(void*)0					// element array buffer offset
								);

				glBindVertexArray(0);
				glBindBuffer(GL_ARRAY_BUFFER, 0);
				glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
				glUseProgram(0);
				
			}

			// -----------------------------------------------------------------------------------
			
			void DrawMeshDirectionalLight(vml::views::View *view,vml::models::Model3d *model)
			{
				if (model == nullptr)
					vml::os::Error("DebugRender : Null model cam for mesh directional light rendering");
				if (view == nullptr)
					vml::os::Error("DebugRender : Null matrix cam for mesh directional light rendering");
				
				// retrieve model shader pointer

				const vml::shaders::GlShaderProgram *shader = model->GetShader();

				// get shader

				glUseProgram(shader->GetID());

				// set shader locations

				glUniformMatrix4fv(shader->GetViewMatrixLocation()               , 1, GL_FALSE, view->GetVptr());
				glUniformMatrix4fv(shader->GetProjectionMatrixLocation()         , 1, GL_FALSE, view->GetPptr());
				glUniformMatrix4fv(shader->GetModelMatrixLocation()              , 1, GL_FALSE, model->GetMptr());
				glUniformMatrix3fv(shader->GetNormalMatrixLocation()             , 1, GL_FALSE, model->GetNVptr());
				glUniformMatrix4fv(shader->GetModelViewMatrixLocation()          , 1, GL_FALSE, model->GetMVptr());
				glUniformMatrix4fv(shader->GetModelViewProjectionMatrixLocation(), 1, GL_FALSE, model->GetMVPptr());

/*				glm::vec4 MaterialAmbient(0.5f, 0.5f, 0.5f, 1);
				glm::vec4 MaterialDiffuse(1, 1, 1, 1);
				glm::vec4 MaterialSpecular(1, 0, 0, 1);
				float MaterialShininess = 100.1f;

				glUniform4fv(shader->GetMaterialAmbientLocation(), 1,  &MaterialAmbient[0]);
				glUniform4fv(shader->GetMaterialDiffuseLocation(), 1,  &MaterialDiffuse[0]);
				glUniform4fv(shader->GetMaterialSpecularLocation(), 1, &MaterialSpecular[0]);
				glUniform1f(shader->GetMaterialShininessLocation(),     MaterialShininess);
				*/
				
				glUniform4fv(shader->GetMaterialAmbientLocation()  , 1, &DebugMaterial->GetAmbient()[0]);
				glUniform4fv(shader->GetMaterialDiffuseLocation()  , 1, &DebugMaterial->GetDiffuse()[0]);
				glUniform4fv(shader->GetMaterialSpecularLocation() , 1, &DebugMaterial->GetSpecular()[0]);
				glUniform1f(shader->GetMaterialShininessLocation()    ,  DebugMaterial->GetShininess());
				
				DirectionalLight.CameraSpaceDirection = glm::normalize(view->GetView()*DirectionalLight.Direction);

				glUniform4fv(shader->GetLightAmbientLocation()     , 1, &DirectionalLight.Ambient[0]);
				glUniform4fv(shader->GetLightDiffuseLocation()     , 1, &DirectionalLight.Diffuse[0]);
				glUniform4fv(shader->GetLightSpecularLocation()    , 1, &DirectionalLight.Specular[0]);
				glUniform4fv(shader->GetLightDirectionLocation()   , 1, &DirectionalLight.Direction[0]);
				glUniform4fv(shader->GetLightCameraSpaceLocation() , 1, &DirectionalLight.CameraSpaceDirection[0]);
				glUniform1f(shader->GetLightPowerLocation()           ,  DirectionalLight.Power);

				// draw mesh

				const vml::meshes::Mesh3d *mesh = model->GetCurrentMesh();

				glEnable(GL_CULL_FACE);

				glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
				glEnable(GL_CULL_FACE);

				glBindVertexArray(mesh->GetVAOId());

				glDrawElements(
								GL_TRIANGLES,				// mode
								mesh->GetIndicesCount(),	// count
								GL_UNSIGNED_INT,			// type
								(void*)0					// element array buffer offset
							);

				glBindVertexArray(0);
				glBindBuffer(GL_ARRAY_BUFFER, 0);
				glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
				glUseProgram(0);

			}

			// -----------------------------------------------------------------------------------

			void DrawMeshPBRPointLight(vml::models::Model3d *model, vml::views::View *view)
			{
				if (model == nullptr)
					vml::os::Error("DebugRender : Null model cam for mesh point light rendering");
				if (view == nullptr)
					vml::os::Error("DebugRender : Null view matrix cam for mesh point light rendering");
				
				// retrieve model shader pointer

				const vml::shaders::GlShaderProgram *shader = model->GetShader();
				
				GLuint shaderProgram = shader->GetID();
			
				const vml::meshes::Mesh3d *mesh = model->GetCurrentMesh();

				glUseProgram(shaderProgram);

				glUniformMatrix4fv(shader->GetViewMatrixLocation(), 1, GL_FALSE, view->GetVptr());
				glUniformMatrix4fv(shader->GetProjectionMatrixLocation(), 1, GL_FALSE, view->GetPptr());
				glUniformMatrix4fv(shader->GetModelMatrixLocation(), 1, GL_FALSE, model->GetMptr());
				glUniformMatrix3fv(shader->GetNormalMatrixLocation(), 1, GL_FALSE, model->GetNVptr());
				glUniformMatrix4fv(shader->GetModelViewMatrixLocation(), 1, GL_FALSE, model->GetMVptr());
				glUniformMatrix4fv(shader->GetModelViewProjectionMatrixLocation(), 1, GL_FALSE, model->GetMVPptr());
	
				glUniform3f(shader->GetAlbedoLocation()    , model->PBRMaterial.Albedo.r, model->PBRMaterial.Albedo.g, model->PBRMaterial.Albedo.b);
				glUniform1f(shader->GetAOLocation()        , model->PBRMaterial.AO);
				glUniform1f(shader->GetMetallicLocation()  , model->PBRMaterial.Metallic);
				glUniform1f(shader->GetRoughnessLocation() , model->PBRMaterial.Roughness);

				// lights

				for(size_t i=0; i< PbrLights; ++i)
				{
					glm::vec3 pbrlightcolor = PbrLightColors[i] * PbrLightPower[i];
					LightPositionsTransformed[i] = glm::vec3(view->GetView() * glm::vec4(PbrLightPositions[i].x, PbrLightPositions[i].y, PbrLightPositions[i].z, 1));
					glUniform3f(PbrLightPositionsLocation[i], LightPositionsTransformed[i].x, LightPositionsTransformed[i].y, LightPositionsTransformed[i].z);
					glUniform1i(PbrLightTypeLocation[i], PbrLightType[i]);
					glUniform3f(PbrLightColorsLocation[i], pbrlightcolor.x, pbrlightcolor.y, pbrlightcolor.z);
				}

				glUniform1ui(PbrLightCountLocation, PbrLights);

				glBindVertexArray(mesh->GetVAOId());

				glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
				glEnable(GL_CULL_FACE);

				glDrawElements(
								GL_TRIANGLES,					// mode
								mesh->GetIndicesCount(),		// count
								GL_UNSIGNED_INT,				// type
								(void*)0						// element array buffer offset
							);

				// unbind everything

				glBindVertexArray(0);
				glBindBuffer(GL_ARRAY_BUFFER, 0);
				glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
				glUseProgram(0);
				
			}

			// -----------------------------------------------------------------------------------
			
			void DrawMeshTexturedTransparent(vml::models::Model3d *model, vml::views::View *view)
			{
				if (model == nullptr)
					vml::os::Error("DebugRender : Null model cam for mesh point light rendering");
				if (view == nullptr)
					vml::os::Error("DebugRender : Null view matrix cam for mesh point light rendering");

				// draw mesh
				
				if (!model->HasTextures())
					vml::os::Error("DebugRender : Model has no textures");

				const vml::meshes::Mesh3d *Mesh = model->GetCurrentMesh();
				vml::shaders::GlShaderProgram *shader = vml::ShaderStore->TextureShader;
				GLuint ShaderProgram = shader->GetID();
				GLuint textureid = model->GetTexture(0)->GetID();

				glUseProgram(ShaderProgram);
				glUniformMatrix4fv(shader->GetModelViewProjectionMatrixLocation(), 1, GL_FALSE, model->GetMVPptr());

				glActiveTexture(GL_TEXTURE0);
				glBindTexture(GL_TEXTURE_2D, textureid);
				glUniform1i(glGetUniformLocation(ShaderProgram, "TextureSampler"), 0);
				
				glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
				glDisable(GL_CULL_FACE);
				glEnable(GL_BLEND);
				glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

				glBindVertexArray(Mesh->GetVAOId());

				glDrawElements(
					GL_TRIANGLES,					// mode
					Mesh->GetIndicesCount(),		// count
					GL_UNSIGNED_INT,				// type
					(void*)0						// element array buffer offset
				);

				glEnable(GL_CULL_FACE);
				glDisable(GL_BLEND);
				glBindTexture(GL_TEXTURE_2D, 0);
				glBindVertexArray(0);
				glBindBuffer(GL_ARRAY_BUFFER, 0);
				glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
				glUseProgram(0);
				
				/*
				glm::vec4 col = vml::colors::Yellow;
				const vml::meshes::Mesh3d *Mesh = model->GetMesh();
				vml::shaders::GlShaderProgram *shader = vml::ShaderStore->SingleColorShader;
				GLuint shaderprogram = shader->GetID();

				glUseProgram(shaderprogram);

				glUniformMatrix4fv(shader->GetModelViewProjectionMatrixLocation(), 1, GL_FALSE, model->GetMVPptr());

				glUniform4f(shader->GetColorLocation(), col[0], col[1], col[2], col[3]);

				glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
				glEnable(GL_CULL_FACE);

				glBindVertexArray(Mesh->GetVAOId());

				glDrawElements(
					GL_TRIANGLES,					// mode
					Mesh->GetIndicesCount(),		// count
					GL_UNSIGNED_INT,				// type
					(void*)0						// element array buffer offset
				);

				// unbind everything

				glBindVertexArray(0);
				glBindBuffer(GL_ARRAY_BUFFER, 0);
				glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
				glUseProgram(0);
*/				

			}

			// -----------------------------------------------------------------------------------
			// draw meshes according to shader

			void DrawMesh(vml::views::View *view,vml::models::Model3d *model)
			{
				if (model == nullptr)
					vml::os::Error("DebugRender : Null model for mesh point light rendering");
				if (view == nullptr)
					vml::os::Error("DebugRender : Null matrix cam for mesh directional light rendering");
				if ( !model->GetShader() )
					vml::os::Error("DebugRender : Null shader effect attached for mesh %s",vml::strings::StringConverter::FromStringToWString(model->GetScreenName().c_str()));
				
				const vml::shaders::GlShaderProgram *shader = model->GetShader();

				switch (shader->GetType())
				{
					case vml::shaders::GlShaderProgram::DIRECTIONAL_LIGHT:		DrawMeshDirectionalLight(view,model);	 	break;
					case vml::shaders::GlShaderProgram::POINT_LIGHT:			DrawMeshPointLight(view,model);				break;
					case vml::shaders::GlShaderProgram::PBR_POINT_LIGHT:		DrawMeshPBRPointLight(model, view);			break;
					case vml::shaders::GlShaderProgram::TEXTURED_NO_LIGHT:	 	DrawMeshTexturedTransparent(model, view);	break;
				}
			}

			// -----------------------------------------------------------------------------------
			// draw objcect
			
			void DrawObject(vml::views::View *view,vml::objects::Object3d *object, bool drawpoints=false)
			{
				if (object == nullptr)
					vml::os::Error("DebugRender : Null object for objects rendering");
				if (view == nullptr)
					vml::os::Error("DebugRender : Null matrix cam for object rendering");
				
				for (size_t i = 0; i < object->Models.size(); ++i)
				{
					if (!object->Models[i]->IsInvisible())
					{
					
						if (object->Models[i]->GetDebugRenderMode() == vml::models::Model3d::RENDER_SOLID)
							DrawMesh(view,object->Models[i]);
						else if (object->Models[i]->GetDebugRenderMode() == vml::models::Model3d::RENDER_WIRE)
							DrawMeshWire(view,object->Models[i], WireFrameColor);
					}
				}

				// draw bounding box if asked

				bool drawaabbox = object->IsAABoundingBoxVisible();
				bool drawaobbox = object->IsAOBoundingBoxVisible();
				bool drawbsphere = object->IsBoundingSphereVisible();
				bool selected = object->IsSelected();
				bool hovered = object->IsHovered();

				if (drawaabbox)
				{
					if (object->IsObjectInFrustum()) DrawAABBox(view,object, vml::colors::Green, drawpoints);
					if (object->IsObjectIntersectedByFrustum()) DrawAABBox(view,object, vml::colors::Red, drawpoints);
				}

				if (drawaobbox)
				{
					if (object->IsObjectInFrustum()) DrawAOBBox(view,object, vml::colors::Green, drawpoints);
					if (object->IsObjectIntersectedByFrustum()) DrawAOBBox(view,object, vml::colors::Red, drawpoints);
				}

				if (drawbsphere)
				{
					if (object->IsObjectInFrustum()) DrawSphere(view,object, vml::colors::Green);
					if (object->IsObjectIntersectedByFrustum()) DrawSphere(view,object, vml::colors::Red);
				}

				if ( selected && !hovered )
				{
					DrawAABBox(view,object, vml::colors::Blue);
				}

				if ( selected && hovered)
				{
					DrawAABBox(view,object, vml::colors::Yellow);
				}

				// draw bounding box's submodels if requested , and if object is composed by submodels

//				if (object->GetModelsCount() > 1)
				{
					for (size_t i = 0; i < object->Models.size(); ++i)
					{
						vml::models::Model3d *model = object->Models[i];

						bool drawaabbox = model->IsAABoundingBoxVisible();
						bool drawaobbox = model->IsAOBoundingBoxVisible();
						bool drawbsphere = model->IsBoundingSphereVisible();
						bool drawrefsystem = model->IsRefSystemVisible();
						bool selected = model->IsSelected();
						unsigned int test = model->GetCullingFlags();
						
						if (drawaabbox )
						{
							if (model->IsModelInFrusutm()) DrawAABBox(view,model, vml::colors::Green, drawpoints);
							if (model->IsModelIntersectedByFrustum()) DrawAABBox(view,model, vml::colors::Red, drawpoints);
						}

						if (drawaobbox)
						{
							if (model->IsModelInFrusutm()) DrawAOBBox(view,model, vml::colors::Green, drawpoints);
							if (model->IsModelIntersectedByFrustum()) DrawAOBBox(view,model, vml::colors::Red, drawpoints);
						}

						if (drawbsphere)
						{
							if (model->IsModelInFrusutm()) DrawSphere(view,model, vml::colors::Green);
							if (model->IsModelIntersectedByFrustum()) DrawSphere(view,model, vml::colors::Red);
						}
						
						if (drawrefsystem)
						{
							if (model->IsModelInFrusutm() || model->IsModelIntersectedByFrustum()) DrawModelRefSystem(view,model);
						}

						if (selected)
						{
							DrawAABBox(view,model, vml::colors::Blue, drawpoints);
						}
					}
				}

				for (size_t i = 0; i < object->GetEllipsoidCollidersCount(); ++i)
				{
					vml::geo3d::collisions::EllipsoidCollider* collider = object->GetEllipsoidCollider(i);

					if (collider->Visible)
					{
						DrawColliderEllipsoid(view,collider);
					}
				}
			}

			// -----------------------------------------------------------------------------------
			// draw objects

			void DrawObjects(vml::views::View *view,bool drawbboxpoints=false)
			{
				if (view == nullptr)
					vml::os::Error("DebugRender : Null matrix cam for object rendering");

				for (size_t i = 0; i < ObjectManager->Objects.size(); ++i)
				{
					if (ObjectManager->Objects[i]->GetCullingFlags() != vml::objects::Object3d::FRUSTUM_OUT)
					{
						DrawObject(view,ObjectManager->Objects[i], drawbboxpoints);
					}
				}
			}

			// -----------------------------------------------------------------------------------

			void DrawModelRefSystem(vml::views::View *view, vml::models::Model3d *model, float length = 10.0f)
			{
				glm::vec3 P0 = model->GetTransformedPosition();
				DrawArrow(view,P0, P0 + length * model->Right, vml::colors::Green);
				DrawArrow(view, P0, P0 + length * model->Up, vml::colors::Blue);
				DrawArrow(view, P0, P0 + length * model->Forward, vml::colors::Red);
			}

			// -----------------------------------------------------------------------------------

			void DrawModelForwardVector(vml::views::View *view,vml::models::Model3d *model, float length = 10.0f)
			{
				glm::vec3 P0 = model->GetPosition();
				DrawArrow(view,P0, P0 + length * model->Forward, vml::colors::Red);
			}

			// -----------------------------------------------------------------------------------

			void DrawModelRightVector(vml::views::View *view,vml::models::Model3d *model, float length = 10.0f)
			{
				glm::vec3 P0 = model->GetPosition();
				DrawArrow(view,P0, P0 + length * model->Right, vml::colors::Green);
			}

			// -----------------------------------------------------------------------------------

			void DrawModelUpVector(vml::views::View *view, vml::models::Model3d *model, float length = 10.0f)
			{
				glm::vec3 P0 = model->GetPosition();
				DrawArrow(view,P0, P0 + length * model->Up, vml::colors::Blue);
			}

			// -----------------------------------------------------------------------------------

			void DrawObjectRefSystem(vml::views::View *view, vml::objects::Object3d *object, float length = 10.0f)
			{
				glm::vec3 P0 = object->GetPosition();
				vml::models::Model3d *model = object->GetRootModel();
				DrawArrow(view,P0, P0 + length * model->Right, vml::colors::Green);
				DrawArrow(view,P0, P0 + length * model->Up, vml::colors::Blue);
				DrawArrow(view,P0, P0 + length * model->Forward, vml::colors::Red);
			}

			// -----------------------------------------------------------------------------------

			void DrawObjectUpVector(vml::views::View *view,vml::objects::Object3d *object, float length = 10.0f)
			{
				glm::vec3 P0 = object->GetPosition();
				vml::models::Model3d *model = object->GetRootModel();
				DrawArrow(view,P0, P0 + length * model->Up, vml::colors::Blue);
			}

			// -----------------------------------------------------------------------------------

			void DrawObjectRightVector(vml::views::View *view, vml::objects::Object3d *object, float length = 10.0f)
			{
				glm::vec3 P0 = object->GetPosition();
				vml::models::Model3d *model = object->GetRootModel();
				DrawArrow(view,P0, P0 + length * model->Right, vml::colors::Green);
			}

			// -----------------------------------------------------------------------------------

			void DrawObjectForwardVector(vml::views::View *view, vml::objects::Object3d *object, float length = 10.0f)
			{
				glm::vec3 P0 = object->GetPosition();
				vml::models::Model3d *model = object->GetRootModel();
				DrawArrow(view,P0, P0 + length * model->Forward, vml::colors::Red);
			}

			// -----------------------------------------------------------------------------------
			// draw objects

			void DrawObjectFrustum(vml::views::View *view,vml::objects::Object3d *object)
			{
				if (!object->HasFrustum()) return;

				DrawPoint(view,object->Frustum.A0, vml::colors::Red);
				DrawPoint(view,object->Frustum.B0, vml::colors::Green);
				DrawPoint(view,object->Frustum.C0, vml::colors::Blue);
				DrawPoint(view,object->Frustum.D0, vml::colors::Yellow);

				DrawPoint(view,object->Frustum.A1, vml::colors::Red);
				DrawPoint(view,object->Frustum.B1, vml::colors::Green);
				DrawPoint(view,object->Frustum.C1, vml::colors::Blue);
				DrawPoint(view,object->Frustum.D1, vml::colors::Yellow);
				
				glm::vec3 N0(object->Frustum.Planes[0].x, object->Frustum.Planes[0].y, object->Frustum.Planes[0].z);
				glm::vec3 N1(object->Frustum.Planes[1].x, object->Frustum.Planes[1].y, object->Frustum.Planes[1].z);
				glm::vec3 N2(object->Frustum.Planes[2].x, object->Frustum.Planes[2].y, object->Frustum.Planes[2].z);
				glm::vec3 N3(object->Frustum.Planes[3].x, object->Frustum.Planes[3].y, object->Frustum.Planes[3].z);
				glm::vec3 N4(object->Frustum.Planes[4].x, object->Frustum.Planes[4].y, object->Frustum.Planes[4].z);
				glm::vec3 N5(object->Frustum.Planes[5].x, object->Frustum.Planes[5].y, object->Frustum.Planes[5].z);

				DrawLine(view,object->Frustum.A0, object->Frustum.A1, vml::colors::White, vml::colors::Wheat);
				DrawLine(view,object->Frustum.A1, object->Frustum.D1, vml::colors::White, vml::colors::Wheat);
				DrawLine(view,object->Frustum.D0, object->Frustum.D1, vml::colors::White, vml::colors::Wheat);
				DrawLine(view,object->Frustum.A0, object->Frustum.D0, vml::colors::White, vml::colors::Wheat);
				
				DrawLine(view,object->Frustum.A0, object->Frustum.A1, vml::colors::White, vml::colors::Wheat);
				DrawLine(view,object->Frustum.A1, object->Frustum.B1, vml::colors::White, vml::colors::Wheat);
				DrawLine(view,object->Frustum.B1, object->Frustum.B0, vml::colors::White, vml::colors::Wheat);
				DrawLine(view,object->Frustum.B0, object->Frustum.A0, vml::colors::White, vml::colors::Wheat);
				
				DrawLine(view,object->Frustum.B0, object->Frustum.B1, vml::colors::White, vml::colors::Wheat);
				DrawLine(view,object->Frustum.B1, object->Frustum.C1, vml::colors::White, vml::colors::Wheat);
				DrawLine(view,object->Frustum.C1, object->Frustum.C0, vml::colors::White, vml::colors::Wheat);
				DrawLine(view,object->Frustum.C0, object->Frustum.B0, vml::colors::White, vml::colors::Wheat);
				
				DrawLine(view,object->Frustum.D1, object->Frustum.C1, vml::colors::White, vml::colors::Wheat);
				DrawLine(view,object->Frustum.C0, object->Frustum.C1, vml::colors::White, vml::colors::Wheat);
				DrawLine(view,object->Frustum.C0, object->Frustum.D0, vml::colors::White, vml::colors::Wheat);
				DrawLine(view,object->Frustum.D1, object->Frustum.D0, vml::colors::White, vml::colors::Wheat);
				
				DrawLine(view, object->Frustum.A0, object->Frustum.B0, vml::colors::White, vml::colors::Wheat);
				DrawLine(view, object->Frustum.B0, object->Frustum.C0, vml::colors::White, vml::colors::Wheat);
				DrawLine(view, object->Frustum.C0, object->Frustum.D0, vml::colors::White, vml::colors::Wheat);
				DrawLine(view, object->Frustum.A0, object->Frustum.D0, vml::colors::White, vml::colors::Wheat);
				
				DrawLine(view, object->Frustum.A1, object->Frustum.B1, vml::colors::White, vml::colors::Wheat);
				DrawLine(view, object->Frustum.B1, object->Frustum.C1, vml::colors::White, vml::colors::Wheat);
				DrawLine(view, object->Frustum.C1, object->Frustum.D1, vml::colors::White, vml::colors::Wheat);
				DrawLine(view, object->Frustum.A1, object->Frustum.D1, vml::colors::White, vml::colors::Wheat);

			//	DrawArrow(object->Frustum.A0, object->Frustum.A0 + N0 * 10.0f, vml::colors::Blue, view);
			//	DrawArrow(object->Frustum.A0, object->Frustum.A0 + N1 * 10.0f, vml::colors::Blue, view);
			//	DrawArrow(object->Frustum.C0, object->Frustum.C0 + N2 * 10.0f, vml::colors::Blue, view);
			//	DrawArrow(object->Frustum.C0, object->Frustum.C0 + N3 * 10.0f, vml::colors::Blue, view);
			//	DrawArrow(object->Frustum.A0, object->Frustum.A0 + N4 * 10.0f, vml::colors::Blue, view);
			//	DrawArrow(object->Frustum.A1, object->Frustum.A1 + N5 * 10.0f, vml::colors::Blue, view);
				
			}

			// -----------------------------------------------------------------------------------
			// draw points lights

			void DrawPointLights(vml::views::View *view)
			{
				if (view == nullptr)
					vml::os::Error("Null matrix cam for point light rendering");

				DrawPoint(view, glm::vec3(DirectionalLight.Direction),vml::colors::White);
			}

			// -----------------------------------------------------------------------------------

			void DrawArrow(vml::views::View *view, const glm::vec3& a, const glm::vec3& b, const glm::vec4 &color, float f=1.0f)
			{
				if (view == nullptr)
					vml::os::Error("DebugRender : Null matrix cam for ref system rendering");

				// get View and projection matrices
				
				const glm::mat4  &V = view->GetView();
				const glm::mat4  &P = view->GetProjection();
				glm::mat4  M;
				glm::mat4  AxisMVP;
				glm::mat4  ArrowMVP;
				glm::mat4  XAxisMV;
				glm::mat4  XArrowMV;
				glm::mat3  XAxisN, ArrowN;
				glm::mat4 ParentM;
				GLuint shaderProgram;
				float *A;
				float *ChildMatrix;
				float *NormalMatrix;
				float *MVMatrix;
				float Lenght;
				float AxisScale;
				float ArrowScale;
				float Determinant;
				glm::vec3 up, right, forward, direction;

				// keep the axisscale constant 
				// even at far distances to discern axis

				direction = b - a;
				
				if (direction.x > -vml::math::EPSILON && direction.x <vml::math::EPSILON ) direction.x += vml::math::EPSILON;
				if (direction.y > -vml::math::EPSILON && direction.y <vml::math::EPSILON ) direction.y += vml::math::EPSILON;
				if (direction.z > -vml::math::EPSILON && direction.z <vml::math::EPSILON ) direction.z += vml::math::EPSILON;

				AxisScale = 0.06f*f;
				ArrowScale = 0.24f*f;
				
				Lenght = sqrtf( direction.x*direction.x + direction.y*direction.y + direction.z*direction.z)-ArrowScale/2;

				// get parent matrix pointer

				A = glm::value_ptr(ParentM);
				
				up = glm::vec3(0, 1, 0);

				direction = glm::normalize(direction);

				if (direction.x == 0.0f && direction.y == 1.0f && direction.z == 0.0f)
				{
					right = glm::vec3(1, 0, 0);
					forward = glm::vec3(0, 0, -1);
				}
				else
				{
					right = glm::cross(up, direction);
					right = glm::normalize(right);
					forward = glm::cross(direction, right);
					forward = glm::normalize(forward);
				}

				A[ 0] = direction.x;
				A[ 1] = direction.y;
				A[ 2] = direction.z;
				A[ 3] = 0;
				A[ 4] = right.x;
				A[ 5] = right.y;
				A[ 6] = right.z;
				A[ 7] = 0;
				A[ 8] = forward.x;
				A[ 9] = forward.y;
				A[10] = forward.z;
				A[11] = 0;
				A[12] = a.x;
				A[13] = a.y;
				A[14] = a.z;
				A[15] = 1;

				// create x-axis matrix

				// get child matrix pointer

				ChildMatrix = glm::value_ptr(M);

				// compute model matrix

				ChildMatrix[0] = Lenght;
				ChildMatrix[1] = 0;
				ChildMatrix[2] = 0;
				ChildMatrix[3] = 0;
				ChildMatrix[4] = 0;
				ChildMatrix[5] = AxisScale;
				ChildMatrix[6] = 0;
				ChildMatrix[7] = 0;
				ChildMatrix[8] = 0;
				ChildMatrix[9] = 0;
				ChildMatrix[10] = AxisScale;
				ChildMatrix[11] = 0;
				ChildMatrix[12] = Lenght * 0.5f;
				ChildMatrix[13] = 0;
				ChildMatrix[14] = 0;
				ChildMatrix[15] = 1;

				// concatenate parent and child matrices

				M = ParentM * M;
				XAxisMV = V * M;
				AxisMVP = P * XAxisMV;

				// get normal matrix pointer

				NormalMatrix = glm::value_ptr(XAxisN);

				// get model * view matrix

				MVMatrix = glm::value_ptr(M);

				// normal matrix is computed as the inverse transpose
				// of the model view matrix, this causes the 
				// first 3x3 order for this matrix is meant to be divided 
				// by each scaling factor along correspondig anxes, so 
				// we need to unskew normal matrix

				Determinant = 1.0f / (+ MVMatrix[0] * (MVMatrix[5] * MVMatrix[10] - MVMatrix[6] * MVMatrix[9])
									  - MVMatrix[1] * (MVMatrix[4] * MVMatrix[10] - MVMatrix[6] * MVMatrix[8])
									  + MVMatrix[2] * (MVMatrix[4] * MVMatrix[ 9] - MVMatrix[5] * MVMatrix[8]));

				NormalMatrix[0] = +(MVMatrix[5] * MVMatrix[10] - MVMatrix[9] * MVMatrix[6]) * Determinant;
				NormalMatrix[1] = -(MVMatrix[4] * MVMatrix[10] - MVMatrix[8] * MVMatrix[6]) * Determinant;
				NormalMatrix[2] = +(MVMatrix[4] * MVMatrix[ 9] - MVMatrix[8] * MVMatrix[5]) * Determinant;
				NormalMatrix[3] = -(MVMatrix[1] * MVMatrix[10] - MVMatrix[9] * MVMatrix[2]) * Determinant;
				NormalMatrix[4] = +(MVMatrix[0] * MVMatrix[10] - MVMatrix[8] * MVMatrix[2]) * Determinant;
				NormalMatrix[5] = -(MVMatrix[0] * MVMatrix[ 9] - MVMatrix[8] * MVMatrix[1]) * Determinant;
				NormalMatrix[6] = +(MVMatrix[1] * MVMatrix[ 6] - MVMatrix[5] * MVMatrix[2]) * Determinant;
				NormalMatrix[7] = -(MVMatrix[0] * MVMatrix[ 6] - MVMatrix[4] * MVMatrix[2]) * Determinant;
				NormalMatrix[8] = +(MVMatrix[0] * MVMatrix[ 5] - MVMatrix[4] * MVMatrix[1]) * Determinant;

				// create x-arrow matrix

				// get child matrix pointer

				ChildMatrix = glm::value_ptr(M);

				// compute model matrix

				ChildMatrix[0] = 0;
				ChildMatrix[1] = -ArrowScale;
				ChildMatrix[2] = 0;
				ChildMatrix[3] = 0;
				ChildMatrix[4] = ArrowScale;
				ChildMatrix[5] = 0;
				ChildMatrix[6] = 0;
				ChildMatrix[7] = 0;
				ChildMatrix[8] = 0;
				ChildMatrix[9] = 0;
				ChildMatrix[10] = ArrowScale;
				ChildMatrix[11] = 0;
				ChildMatrix[12] = Lenght;
				ChildMatrix[13] = 0;
				ChildMatrix[14] = 0;
				ChildMatrix[15] = 1;

				// concatenate parent and child matrices

				M = ParentM * M;
				XArrowMV = V * M;
				ArrowMVP = P * XArrowMV;

				// get normal matrix pointer

				NormalMatrix = glm::value_ptr(ArrowN);

				// get model * view matrix

				MVMatrix = glm::value_ptr(M);

				// normal matrix is computed as the inverse transpose
				// of the model view matrix, this causes the 
				// first 3x3 order for this matrix is meant to be divided 
				// by each scaling factor along correspondig anxes, so 
				// we need to unskew normal matrix

				Determinant = 1.0f / (+ MVMatrix[0] * (MVMatrix[5] * MVMatrix[10] - MVMatrix[6] * MVMatrix[9])
									  - MVMatrix[1] * (MVMatrix[4] * MVMatrix[10] - MVMatrix[6] * MVMatrix[8])
									  + MVMatrix[2] * (MVMatrix[4] * MVMatrix[ 9] - MVMatrix[5] * MVMatrix[8]));

				NormalMatrix[0] = +(MVMatrix[5] * MVMatrix[10] - MVMatrix[9] * MVMatrix[6]) * Determinant;
				NormalMatrix[1] = -(MVMatrix[4] * MVMatrix[10] - MVMatrix[8] * MVMatrix[6]) * Determinant;
				NormalMatrix[2] = +(MVMatrix[4] * MVMatrix[ 9] - MVMatrix[8] * MVMatrix[5]) * Determinant;
				NormalMatrix[3] = -(MVMatrix[1] * MVMatrix[10] - MVMatrix[9] * MVMatrix[2]) * Determinant;
				NormalMatrix[4] = +(MVMatrix[0] * MVMatrix[10] - MVMatrix[8] * MVMatrix[2]) * Determinant;
				NormalMatrix[5] = -(MVMatrix[0] * MVMatrix[ 9] - MVMatrix[8] * MVMatrix[1]) * Determinant;
				NormalMatrix[6] = +(MVMatrix[1] * MVMatrix[ 6] - MVMatrix[5] * MVMatrix[2]) * Determinant;
				NormalMatrix[7] = -(MVMatrix[0] * MVMatrix[ 6] - MVMatrix[4] * MVMatrix[2]) * Determinant;
				NormalMatrix[8] = +(MVMatrix[0] * MVMatrix[ 5] - MVMatrix[4] * MVMatrix[1]) * Determinant;
				
				// drawing

				// x axis

				float Ambient[4];
				float Diffuse[4];
				float Specular[4];

				vml::lighttype::DirectionalLight DirectionalLight;
				DirectionalLight.Ambient   = glm::vec4(0.4f, 0.4f, 0.4f, 1.0f);
				DirectionalLight.Diffuse   = glm::vec4(0.6f, 0.6f, 0.6f, 1.0f);
				DirectionalLight.Specular  = glm::vec4(0.0f, 0.0f, 0.0f, 1.0f);
				DirectionalLight.Direction = glm::vec4(1, 1, 0, 0);
				DirectionalLight.Power = 2.5f;
				DirectionalLight.CameraSpaceDirection = glm::normalize(view->GetView()*DirectionalLight.Direction);

				vml::shaders::GlShaderProgram *shader = vml::ShaderStore->DirectionalLightShader;

				shaderProgram = shader->GetID();

				glUseProgram(shaderProgram);

				// Setup material parameters

				glUniformMatrix4fv(shader->GetViewMatrixLocation(), 1, GL_FALSE, glm::value_ptr(V));
				glUniformMatrix3fv(shader->GetNormalMatrixLocation(), 1, GL_FALSE, glm::value_ptr(XAxisN));
				glUniformMatrix4fv(shader->GetModelViewMatrixLocation(), 1, GL_FALSE, glm::value_ptr(XAxisMV));
				glUniformMatrix4fv(shader->GetModelViewProjectionMatrixLocation(), 1, GL_FALSE, glm::value_ptr(AxisMVP));

				// Setup a directional light that is shining down the negative z world axis.

				glUniform4fv(shader->GetLightAmbientLocation(), 1, &DirectionalLight.Ambient[0]);
				glUniform4fv(shader->GetLightDiffuseLocation(), 1, &DirectionalLight.Diffuse[0]);
				glUniform4fv(shader->GetLightSpecularLocation(), 1, &DirectionalLight.Specular[0]);
				glUniform4fv(shader->GetLightDirectionLocation(), 1, &DirectionalLight.Direction[0]);
				glUniform4fv(shader->GetLightCameraSpaceLocation(), 1, &DirectionalLight.CameraSpaceDirection[0]);
				glUniform1f(shader->GetLightPowerLocation(), DirectionalLight.Power);

				// Setup a silver material to show off specular lighting.

				Ambient[0] = color.x;
				Ambient[1] = color.y;
				Ambient[2] = color.z;
				Ambient[3] = 1;

				Diffuse[0] = 1;
				Diffuse[1] = 1;
				Diffuse[2] = 1;
				Diffuse[3] = 1;

				Specular[0] = 1;
				Specular[1] = 1;
				Specular[2] = 1;
				Specular[3] = 1;

				glUniform4fv(shader->GetMaterialAmbientLocation(), 1, &Ambient[0]);
				glUniform4fv(shader->GetMaterialDiffuseLocation(), 1, &Diffuse[0]);
				glUniform4fv(shader->GetMaterialSpecularLocation(), 1, &Specular[0]);
				glUniform1f(shader->GetMaterialShininessLocation(), 4.0f);

				glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

				glBindVertexArray(Cube->GetVAOId());

				glDrawElements(
								GL_TRIANGLES,					// mode
								Cube->GetIndicesCount(),		// count
								GL_UNSIGNED_INT,				// type
								(void*)0						// element array buffer offset
							);

				glBindVertexArray(0);
				glBindBuffer(GL_ARRAY_BUFFER, 0);
				glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
				glUseProgram(0);

				// x-arrow

				glUseProgram(shaderProgram);

				glUniformMatrix4fv(shader->GetViewMatrixLocation(), 1, GL_FALSE, glm::value_ptr(V));
				glUniformMatrix3fv(shader->GetNormalMatrixLocation(), 1, GL_FALSE, glm::value_ptr(ArrowN));
				glUniformMatrix4fv(shader->GetModelViewMatrixLocation(), 1, GL_FALSE, glm::value_ptr(XArrowMV));
				glUniformMatrix4fv(shader->GetModelViewProjectionMatrixLocation(), 1, GL_FALSE, glm::value_ptr(ArrowMVP));

				// Setup a directional light that is shining down the negative z world axis.

				glUniform4fv(shader->GetLightAmbientLocation(), 1, &DirectionalLight.Ambient[0]);
				glUniform4fv(shader->GetLightDiffuseLocation(), 1, &DirectionalLight.Diffuse[0]);
				glUniform4fv(shader->GetLightSpecularLocation(), 1, &DirectionalLight.Specular[0]);
				glUniform4fv(shader->GetLightDirectionLocation(), 1, &DirectionalLight.Direction[0]);
				glUniform4fv(shader->GetLightCameraSpaceLocation(), 1, &DirectionalLight.CameraSpaceDirection[0]);
				glUniform1f(shader->GetLightPowerLocation(), DirectionalLight.Power);

				// Setup a silver material to show off specular lighting.

				glUniform4fv(shader->GetMaterialAmbientLocation(), 1, &Ambient[0]);
				glUniform4fv(shader->GetMaterialDiffuseLocation(), 1, &Diffuse[0]);
				glUniform4fv(shader->GetMaterialSpecularLocation(), 1, &Specular[0]);
				glUniform1f(shader->GetMaterialShininessLocation(), 4.0f);

				glBindVertexArray(Pyramid->GetVAOId());
				
				glDrawElements(
								GL_TRIANGLES,				// mode
								Pyramid->GetIndicesCount(),	// count
								GL_UNSIGNED_INT,			// type
								(void*)0					// element array buffer offset
							);

				glBindVertexArray(0);
				glBindBuffer(GL_ARRAY_BUFFER, 0);
				glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
				glUseProgram(0);

			}

			// -----------------------------------------------------------------------------------
			// test axis aligned bounding box vs infinte ray

			bool AABBoxVsRay( vml::views::View *view,
							  vml::models::Model3d *Model,
						      int MouseX,int MouseY,
							  glm::vec3 &P=glm::vec3(0,0,0),glm::vec3 &Q=glm::vec3(0,0,0) )
			{
				glm::vec3 start,end;
				view->UnprojectPosition(MouseX, MouseY, start, end);
				const glm::vec3 *abb = Model->GetAlignedBoundingBox();
				glm::vec3 p, q;
				float tmin, tmax;
				return vml::geo3d::intersections::AABBoxVsRay(abb[0], abb[7], start, end, p, q,tmin,tmax);
			}

			// -----------------------------------------------------------------------------------
			// test axis aligned bounding box vs infinte ray

			bool AABBoxVsRay(vml::views::View *View,
							 vml::objects::Object3d *Object,
						     int MouseX,int MouseY,
							 glm::vec3 &P=glm::vec3(0,0,0),glm::vec3 &Q=glm::vec3(0,0,0) )
			{
				glm::vec3 start,end;
				View->UnprojectPosition(MouseX, MouseY, start, end);
				const glm::vec3 *abb = Object->GetAlignedBoundingBox();
				glm::vec3 p, q;
				float tmin, tmax;
				return vml::geo3d::intersections::AABBoxVsRay(abb[0], abb[7], start, end, p, q,tmin,tmax);
			}

			// -----------------------------------------------------------------------------------
			// test sphere against infinite ray
			
			bool SphereVsRay(vml::views::View *View,
						 	 vml::models::Model3d *Model,
				             int MouseX,int MouseY,
							 glm::vec3 &P=glm::vec3(0,0,0),glm::vec3 &Q=glm::vec3(0,0,0) )
			{
				glm::vec3 start,end;
				View->UnprojectPosition(MouseX, MouseY, start, end);
				const float *mptr=glm::value_ptr( Model->GetM() );
				return vml::geo3d::intersections::SphereVsRay(glm::vec3(mptr[12], mptr[13], mptr[14]),
															  Model->GetRadius(),
															  start,end,
															  P,Q);
			}

			// -----------------------------------------------------------------------------------
			// test sphere against infinite ray

			bool SphereVsRay( vml::views::View *View,
							  vml::objects::Object3d *Object,
				              int MouseX,int MouseY,
							  glm::vec3 &P=glm::vec3(0,0,0),glm::vec3 &Q=glm::vec3(0,0,0) )
			{
				glm::vec3 start,end;
				View->UnprojectPosition(MouseX, MouseY, start, end);
				return vml::geo3d::intersections::SphereVsRay(Object->GetBoundingBoxCenter(), 
															  Object->GetRadius(),
															  start,end,
															  P,Q);
			}

			// -----------------------------------------------------------------------------------
			// init debug shader

			bool Init()
			{
				
				// logging initialisation
				
				Log.Out("Debug Renderer", "*Initting*");

				// setup debug material
			
				DebugMaterial = vml::MaterialStore->DebugMaterial;
				
				// sets initial debug directional light, direction vector has w=0
				
				DirectionalLight.Ambient   = glm::vec4( 1.4f, 1.4f, 1.4f, 1.0f );
				DirectionalLight.Diffuse   = glm::vec4( 1.6f, 1.6f, 1.6f, 1.0f );
				DirectionalLight.Specular  = glm::vec4( 1.0f, 1.0f, 1.0f, 1.0f );
			//	DirectionalLight.Direction = glm::vec4( 0.0f, 2.0f, 2.0f, 0.0f );			
				DirectionalLight.Direction = glm::vec4( 0.0f, 480.0f, 750.0f,0.0f);
				DirectionalLight.Power	   = 1.5f;											

				// sets initial debug point light

				PointLight.Ambient  = glm::vec4( 0.4f,  0.4f, 0.4f, 1.0f);
				PointLight.Diffuse  = glm::vec4( 0.6f,  0.6f, 0.6f, 1.0f);
				PointLight.Specular = glm::vec4( 1.0f,  1.0f, 1.0f, 1.0f);
				PointLight.Position = glm::vec4(10.0f, 10.0f, 0.0f, 1.0f);						
				PointLight.Power    = 3.0f;												
				PointLight.Kq       = 0.00003f;
				
				// create debug meshes

				WireCube	       = new vml::debugrendering::WireCube();
				QuadMesh	       = new vml::debugrendering::Quad();
				SegmentMesh        = new vml::debugrendering::Segment();
				CheckeredPlaneMesh = new vml::debugrendering::CheckeredPlane();
				SinglePointMesh    = new vml::debugrendering::SinglePoint();
				TriangleMesh       = new vml::debugrendering::Triangle();
				TexturedQuadMesh   = new vml::debugrendering::TexturedQuad();
				BillBoardMesh      = new vml::debugrendering::BillBoard();
				Sphere			   = new vml::debugrendering::Sphere();
				Cube			   = new vml::debugrendering::SolidCube();
				Pyramid			   = new vml::debugrendering::Pyramid();

				// create debug textures

				Texture = new vml::textures::Texture(vml::Paths.GetDir("textures\\") + "signaltest.png" , nullptr);
		//		PointLightTexture = new vml::textures::Texture(vml::Paths.GetDir("textures\\") + "pointlight.png", nullptr);

			//	vml::os::Message::Trace("%d %d\n", Texture->GetWidth(), Texture->GetHeight());

				// lights
				
				PbrLightPositions[0] = glm::vec3( -8.0f,   40.0f, 20.0f);
				PbrLightType[0]      = 1;										// 1 for point light , 0 for directional 
				PbrLightPower[0]     = 2500.0f;
				PbrLightColors[0]    = glm::vec3(1, 1, 1);
				PbrLights=1;

				const vml::shaders::GlShaderProgram *shader = vml::ShaderStore->PBRShader;

				GLuint shaderProgram = shader->GetID();

				std::string text;

				for (int i = 0; i < 32; ++i)
				{
					text = "lightPositions[" + vml::strings::StringConverter::FromIntToString(i) + "]";
					PbrLightPositionsLocation[i] = glGetUniformLocation(shaderProgram, text.c_str());
					text = "lightType[" + vml::strings::StringConverter::FromIntToString(i) + "]";
					PbrLightTypeLocation[i] = glGetUniformLocation(shaderProgram, text.c_str());
					text = "lightColors[" + vml::strings::StringConverter::FromIntToString(i) + "]";
					PbrLightColorsLocation[i] = glGetUniformLocation(shaderProgram, text.c_str());
				}

				PbrLightCountLocation = glGetUniformLocation(shaderProgram, "lightCount");

				// init dear imgui lib

				Log.Out("Debug Renderer", "*Initting Dear ImGui*");

				return true;
			}

			// -----------------------------------------------------------------------------------
			// begin render state , starts with default values
			
			void Begin()
			{
				glPolygonMode(GL_FRONT_AND_BACK,GL_FILL);
				// Enable depth test
				glEnable(GL_DEPTH_TEST);
				// Accept fragment if it closer to the camera than the former one
				glDepthFunc(GL_LESS); 
				// Cull triangles whose normal is not towards the camera
				glEnable(GL_CULL_FACE);
				// sets ccw face 
				glFrontFace(GL_CCW);
				// unbind any texture
				glBindTexture(GL_TEXTURE_2D, 0);
				// disable blending
				glDisable(GL_BLEND);
				// ubind texture sampler
				glBindSampler(GL_TEXTURE0, 0);
				// set clear color
				glClearColor(ClearColor.r, ClearColor.g, ClearColor.b, ClearColor.w);
				// Clear required buffers
				glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT); 
			}

			// -----------------------------------------------------------------------------------
			// set default render states back

			void End()
			{
				glPolygonMode(GL_FRONT_AND_BACK,GL_FILL);
				// Enable depth test
				glDisable(GL_DEPTH_TEST);
				// Accept fragment if it closer to the camera than the former one
				glDepthFunc(GL_LESS); 
				// Cull triangles whose normal is not towards the camera
				glDisable(GL_CULL_FACE);
				// unbind any texture
				glBindTexture(GL_TEXTURE_2D, 0);
				// disable blending
				glDisable(GL_BLEND);
				// no shaders
				glUseProgram(0);
			}

			// -----------------------------------------------------------------------------------
			// closes debug renderer and release memory

			bool Close()
			{
				Log.Out("Debug Renderer", "*Closing*");

				// delete meshes
				
				if (Sphere)   { delete Sphere; Sphere = nullptr; }
				if (Pyramid)  { delete Pyramid; Pyramid = nullptr; }
				if (Cube)	  { delete Cube; Cube = nullptr; }
				if (WireCube) { delete WireCube; WireCube = nullptr; }
				if (CheckeredPlaneMesh) { delete CheckeredPlaneMesh; CheckeredPlaneMesh = nullptr; }
				if (SegmentMesh) { delete SegmentMesh; SegmentMesh = nullptr; }
				if (SinglePointMesh) { delete SinglePointMesh; SinglePointMesh = nullptr; }
				if (TriangleMesh) {	delete TriangleMesh; TriangleMesh = nullptr; }
				if (QuadMesh) {	delete QuadMesh; QuadMesh = nullptr; }
				if (TexturedQuadMesh) {	delete TexturedQuadMesh; TexturedQuadMesh = nullptr; }
				if (BillBoardMesh) { delete BillBoardMesh; BillBoardMesh = nullptr; }
				if (PointLightTexture) { delete PointLightTexture; PointLightTexture = nullptr; }

				// delete textures

				if (Texture) delete Texture;
		
				// log out 

				Log.Out("Debug Renderer", "*Closing Dear ImGui*");

				return true;
			}

			// -----------------------------------------------------------------------------------
			// ctor / dtor
				
			CDebugRender()
			{
				
				ClearColor		   = vml::colors::CornFlowerBlue;
				WireFrameColor     = vml::colors::Grey;
				Cube			   = nullptr;
				Pyramid			   = nullptr;
				Sphere			   = nullptr;
				WireCube		   = nullptr;
				CheckeredPlaneMesh = nullptr;
				SegmentMesh		   = nullptr;
				SinglePointMesh    = nullptr;
				TriangleMesh       = nullptr;
				QuadMesh		   = nullptr;
				TexturedQuadMesh   = nullptr;
				BillBoardMesh	   = nullptr;
				Texture			   = nullptr;
				PointLightTexture  = nullptr; 

				for (size_t i = 0; i < 32; ++i)
				{
					PbrLightPositionsLocation[i] = -1;
					PbrLightTypeLocation[i]      = -1;
					PbrLightColorsLocation[i]    = -1;
				}
				
				PbrLightCountLocation = -1;

			}

			~CDebugRender()
			{
			}
			
	};
	
}


