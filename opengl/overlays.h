#pragma once

namespace vml
{
	namespace overlays
	{
		//////////////////////////////////////////////////////////////////
		// effect overlay class

		class EffectOverlay
		{

			protected:

				// ---------------------------------------------------------------
				// 

				std::string							ScreenName;
				std::string							ResourceFileName;
				GLuint								VAOid;								// vertex array object id
				GLuint								VertexBufferObject;					// vertex buffer object
				GLuint								IndexBufferObject;					// surface index buffer object
				std::vector<vml::meshes::Vertex3d>  VertexArray;
				std::vector<unsigned int>			SurfaceIndices;
				GLuint								ShaderProgram;						// shader program 
				GLuint								ViewMatrixLocation;					// view matrix shader location 
				GLuint								ProjectionMatrixLocation;			// projection matrix shader location
				GLuint								ModelMatrixLocation;
				GLuint								NormalMatrixLocation;
				GLuint								ModelViewMatrixLocation;
				GLuint								ModelViewProjectionMatrixLocation;
				glm::mat4							M, MV, MVP, V;
				glm::mat3							N;
				vml::models::Model3d			   *AttachedModel;
				glm::vec3							BoundingBoxCenter;					// bounding box center
				glm::vec3							BoundingBoxMin;						// bounding box minimum
				glm::vec3							BoundingBoxMax;						// bounding box maximum
				glm::vec3							BoundingBoxExtents;					// bounding box dimensions
				glm::vec3							BoundingBoxHalfExtents;				// bounding box dimensions
				glm::vec3							OrientedBoundingBox[8];				// oriented bounding box vertices
				glm::vec3							AlignedBoundingBox[8];				// aligned bounding box vertices
				float								Radius;

				// ---------------------------------------------------------------
				// 

				void ComputeMetrics()
				{
					BoundingBoxMin = glm::vec3(FLT_MAX, FLT_MAX, FLT_MAX);
					BoundingBoxMax = glm::vec3(-FLT_MAX, -FLT_MAX, -FLT_MAX);
					
					size_t n = VertexArray.size();

					for (size_t i = 0; i < n; i++)
					{
						if (VertexArray[i].Pos[0] <= BoundingBoxMin.x) BoundingBoxMin.x = VertexArray[i].Pos[0];
						if (VertexArray[i].Pos[1] <= BoundingBoxMin.y) BoundingBoxMin.y = VertexArray[i].Pos[1];
						if (VertexArray[i].Pos[2] <= BoundingBoxMin.z) BoundingBoxMin.z = VertexArray[i].Pos[2];
						if (VertexArray[i].Pos[0] >= BoundingBoxMax.x) BoundingBoxMax.x = VertexArray[i].Pos[0];
						if (VertexArray[i].Pos[1] >= BoundingBoxMax.y) BoundingBoxMax.y = VertexArray[i].Pos[1];
						if (VertexArray[i].Pos[2] >= BoundingBoxMax.z) BoundingBoxMax.z = VertexArray[i].Pos[2];
					}

					glm::vec3 Center = (BoundingBoxMax + BoundingBoxMin)*0.5f;

					// subtract center from every vertex this centres 
					// the mesh at (0,0,0) in mesh's coordinates

					for (size_t i = 0; i < n; ++i)
					{
						VertexArray[i].Pos[0] -= Center.x;
						VertexArray[i].Pos[1] -= Center.y;
						VertexArray[i].Pos[2] -= Center.z;
						VertexArray[i].Pos[3] = 1;
					}

					BoundingBoxMax -= Center;
					BoundingBoxMin -= Center;
					BoundingBoxExtents = BoundingBoxMax - BoundingBoxMin;
					BoundingBoxHalfExtents = (BoundingBoxMax - BoundingBoxMin)*0.5f;

					// compute mesh bounding sphere

					Radius = -FLT_MAX;

					for (size_t i = 0; i < n; i++)
					{
						float d = VertexArray[i].Pos[0] * VertexArray[i].Pos[0] +
								  VertexArray[i].Pos[1] * VertexArray[i].Pos[1] +
								  VertexArray[i].Pos[2] * VertexArray[i].Pos[2];

						if (d >= Radius) 
							Radius = d;
					}

					Radius = sqrtf(Radius);

				}

				// ---------------------------------------------------------------
				//

				void TransformAttached(vml::views::View *view)
				{

					float *ParentMatrix = AttachedModel->GetMptr();

					// cache scaling factors

					float ParentScale[3];
					float InvParentScale[3];

					ParentScale[0] = AttachedModel->Scaling.x;
					ParentScale[1] = AttachedModel->Scaling.y;
					ParentScale[2] = AttachedModel->Scaling.z;

					InvParentScale[0] = 1.0f / ParentScale[0];
					InvParentScale[1] = 1.0f / ParentScale[1];
					InvParentScale[2] = 1.0f / ParentScale[2];

					// compute eluler matrix

					float scx = Scaling.x;
					float scy = Scaling.y;
					float scz = Scaling.z;

					// get angles

					float Alpha = Rotation.x*vml::math::DEGTORAD;
					float Phi   = Rotation.y*vml::math::DEGTORAD;
					float Theta = Rotation.z*vml::math::DEGTORAD;

					// clamp angles

					if (Alpha < 0.0) Alpha = fmod(Alpha, vml::math::PIMUL2) + vml::math::PIMUL2;
					else if (Alpha > vml::math::PI) Alpha = fmod(Alpha, vml::math::PIMUL2);

					if (Phi < 0.0) Phi = fmod(Phi, vml::math::PIMUL2) + vml::math::PIMUL2;
					else if (Phi > vml::math::PI) Phi = fmod(Phi, vml::math::PIMUL2);

					if (Theta < 0.0) Theta = fmod(Theta, vml::math::PIMUL2) + vml::math::PIMUL2;
					else if (Theta > vml::math::PI) Theta = fmod(Theta, vml::math::PIMUL2);

					// cache trigvalues

					float sx = sin(Alpha);
					float sy = sin(Phi);
					float sz = sin(Theta);
					float cx = cos(Alpha);
					float cy = cos(Phi);
					float cz = cos(Theta);

					// get parent matrix pointer

					float *matrix = glm::value_ptr(M);
					
					if (!UsePivot)
					{
						matrix[0] = (cy*cz)                 * scx;
						matrix[1] = (sx*sy*cz + cx * sz)    * scx;
						matrix[2] = (-cx * sy*cz + sx * sz) * scx;
						matrix[3] = 0;
						matrix[4] = (-cy * sz)              * scy;
						matrix[5] = (-sx * sy*sz + cx * cz) * scy;
						matrix[6] = (cx*sy*sz + sx * cz)    * scy;
						matrix[7] = 0;
						matrix[8] = (sy)* scz;
						matrix[9] = (-sx * cy)              * scz;
						matrix[10] = (cx*cy)                * scz;
						matrix[11] = 0;
						matrix[12] = Position.x;
						matrix[13] = Position.y;
						matrix[14] = Position.z;
						matrix[15] = 1;
			
					}
					else
					{
				
						matrix[ 0] = (cy*cz)                 * scx;
						matrix[ 1] = (sx*sy*cz + cx * sz)    * scx;
						matrix[ 2] = (-cx * sy*cz + sx * sz) * scx;
						matrix[ 3] = 0;
						matrix[ 4] = (-cy * sz)              * scy;
						matrix[ 5] = (-sx * sy*sz + cx * cz) * scy;
						matrix[ 6] = (cx*sy*sz + sx * cz)    * scy;
						matrix[ 7] = 0;
						matrix[ 8] = (sy)* scz;
						matrix[ 9] = (-sx * cy)              * scz;
						matrix[10] = (cx*cy)                 * scz;
						matrix[11] = 0;
						matrix[12] = -Pivot.x*matrix[0] / scx-  Pivot.y*matrix[4] / scy - Pivot.z*matrix[ 8] / scz + Pivot.x + Position.x;
						matrix[13] = -Pivot.x*matrix[1] / scx - Pivot.y*matrix[5] / scy - Pivot.z*matrix[ 9] / scz + Pivot.y + Position.y;
						matrix[14] = -Pivot.x*matrix[2] / scx - Pivot.y*matrix[6] / scy - Pivot.z*matrix[10] / scz + Pivot.z + Position.z;
						matrix[15] = 1;

						/*
							vml::os::Trace("%f %f %f %f\n%f %f %f %f\n%f %f %f %f\n%f %f %f %f\n\n",
										matrix[ 0], matrix[ 1], matrix[ 2], matrix[ 3],
										matrix[ 4], matrix[ 5], matrix[ 6], matrix[ 7],
										matrix[ 8], matrix[ 9], matrix[10], matrix[11],
										matrix[12], matrix[13], matrix[14], matrix[15]);
						*/
					}

					// scale parent matrix

					ParentMatrix[ 0] *= InvParentScale[0];
					ParentMatrix[ 1] *= InvParentScale[0];
					ParentMatrix[ 2] *= InvParentScale[0];
					ParentMatrix[ 4] *= InvParentScale[1];
					ParentMatrix[ 5] *= InvParentScale[1];
					ParentMatrix[ 6] *= InvParentScale[1];
					ParentMatrix[ 8] *= InvParentScale[2];
					ParentMatrix[ 9] *= InvParentScale[2];
					ParentMatrix[10] *= InvParentScale[2];

					// concatenate parent and child matrices

					M = AttachedModel->GetM() * M;

					// rescale parent matrix by its own scaling matrix

					ParentMatrix[ 0] *= ParentScale[0];
					ParentMatrix[ 1] *= ParentScale[0];
					ParentMatrix[ 2] *= ParentScale[0];
					ParentMatrix[ 4] *= ParentScale[1];
					ParentMatrix[ 5] *= ParentScale[1];
					ParentMatrix[ 6] *= ParentScale[1];
					ParentMatrix[ 8] *= ParentScale[2];
					ParentMatrix[ 9] *= ParentScale[2];
					ParentMatrix[10] *= ParentScale[2];

					MVP = view->GetViewProjection() * M;

				}

				// ---------------------------------------------------------------
				// transform matrix if object is not attached 
				
				void TransformUnattached(vml::views::View *view)
				{

					// compute eluler matrix

					float scx = Scaling.x;
					float scy = Scaling.y;
					float scz = Scaling.z;

					// get angles

					float Alpha = Rotation.x*vml::math::DEGTORAD;
					float Phi = Rotation.y*vml::math::DEGTORAD;
					float Theta = Rotation.z*vml::math::DEGTORAD;

					// clamp angles

					if (Alpha < 0.0) Alpha = fmod(Alpha, vml::math::PIMUL2) + vml::math::PIMUL2;
					else if (Alpha > vml::math::PI) Alpha = fmod(Alpha, vml::math::PIMUL2);

					if (Phi < 0.0) Phi = fmod(Phi, vml::math::PIMUL2) + vml::math::PIMUL2;
					else if (Phi > vml::math::PI) Phi = fmod(Phi, vml::math::PIMUL2);

					if (Theta < 0.0) Theta = fmod(Theta, vml::math::PIMUL2) + vml::math::PIMUL2;
					else if (Theta > vml::math::PI) Theta = fmod(Theta, vml::math::PIMUL2);

					// cache trigvalues

					float sx = sin(Alpha);
					float sy = sin(Phi);
					float sz = sin(Theta);
					float cx = cos(Alpha);
					float cy = cos(Phi);
					float cz = cos(Theta);

					// get parent matrix pointer

					float *matrix = glm::value_ptr(M);

					matrix[0] = (cy*cz)                 * scx;
					matrix[1] = (sx*sy*cz + cx * sz)    * scx;
					matrix[2] = (-cx * sy*cz + sx * sz) * scx;
					matrix[3] = 0;
					matrix[4] = (-cy * sz)              * scy;
					matrix[5] = (-sx * sy*sz + cx * cz) * scy;
					matrix[6] = (cx*sy*sz + sx * cz)    * scy;
					matrix[7] = 0;
					matrix[8] = (sy)* scz;
					matrix[9] = (-sx * cy)              * scz;
					matrix[10] = (cx*cy)                * scz;
					matrix[11] = 0;
					matrix[12] = Position.x;
					matrix[13] = Position.y;
					matrix[14] = Position.z;
					matrix[15] = 1;

					// concatenate with an optional matrix
					// note that you have to compute manually this matrix

					M = OptM * M;

					// concatenate optional parent matrix and child matrices

					MVP = view->GetViewProjection() * M;

				}

			public:

				// ---------------------------------------------------------------
				// 

				glm::vec3               Scaling;
				glm::vec3               Rotation;
				glm::vec3               Position;
				glm::vec3				Pivot;
				bool                    Visible;
				bool					UsePivot;
				bool					DisableDepth;
				bool					Opaque;
				vml::textures::Texture *Texture;
				glm::mat4				OptM;

				// ---------------------------------------------------------------
				// 

				float GetRadius()						  const { return Radius; }
				float GetWidth()						  const { return BoundingBoxExtents[0]; }
				float GetHeight()						  const { return BoundingBoxExtents[1]; }
				float GetDepth()						  const { return BoundingBoxExtents[2]; }
				const glm::vec3 &GetBoundingBoxMin()	  const { return BoundingBoxMin; }
				const glm::vec3 &GetBoundingBoxMax()	  const { return BoundingBoxMax; }
				const glm::vec3 &GetBoundingBoxExtents()  const { return BoundingBoxExtents; }
				const std::string &GetResourceFileName()  const { return ResourceFileName; }
				const glm::vec3 *GetOrientedBoundingBox() const { return OrientedBoundingBox; }
				const glm::vec3 *GetAlignedBoundingBox()  const	{ return AlignedBoundingBox; }

				// ---------------------------------------------------------------
				// get tranformed positoion

				glm::vec3 GetTransformedPosition() const
				{
					const float *m = glm::value_ptr(M);
					return glm::vec3(m[12], m[13], m[14]);
				}

				// ---------------------------------------------------------------
				// transform model bounding box

				void Transform(vml::views::View *view)
				{
					if (AttachedModel)
						TransformAttached(view);
					else
						TransformUnattached(view);

					// compute bounding box

					const float *m;
					glm::vec3 minx, miny, minz;
					glm::vec3 maxx, maxy, maxz;

					// compute oriented bounding box
					// the bounding box is computed transforming
					// models' mesh's bounding box by the model's
					// M matrix , which is the T * R * S matrix

					// cache model's M matrix

					m = glm::value_ptr(M);

					// cache transfomred vertices

					minx.x = BoundingBoxMin.x*m[0]; minx.y = BoundingBoxMin.x*m[1]; minx.z = BoundingBoxMin.x*m[2];
					miny.x = BoundingBoxMin.y*m[4]; miny.y = BoundingBoxMin.y*m[5]; miny.z = BoundingBoxMin.y*m[6];
					minz.x = BoundingBoxMin.z*m[8]; minz.y = BoundingBoxMin.z*m[9]; minz.z = BoundingBoxMin.z*m[10];

					maxx.x = BoundingBoxMax.x*m[0]; maxx.y = BoundingBoxMax.x*m[1]; maxx.z = BoundingBoxMax.x*m[2];
					maxy.x = BoundingBoxMax.y*m[4]; maxy.y = BoundingBoxMax.y*m[5]; maxy.z = BoundingBoxMax.y*m[6];
					maxz.x = BoundingBoxMax.z*m[8]; maxz.y = BoundingBoxMax.z*m[9]; maxz.z = BoundingBoxMax.z*m[10];

					// fill models 's axis oriented bounding box
					// the bounding box is composed of 8 vertices
					// organized in a 32 float array

					OrientedBoundingBox[0].x = minx[0] + miny[0] + minz[0] + m[12];
					OrientedBoundingBox[0].y = minx[1] + miny[1] + minz[1] + m[13];
					OrientedBoundingBox[0].z = minx[2] + miny[2] + minz[2] + m[14];

					OrientedBoundingBox[1].x = maxx[0] + miny[0] + minz[0] + m[12];
					OrientedBoundingBox[1].y = maxx[1] + miny[1] + minz[1] + m[13];
					OrientedBoundingBox[1].z = maxx[2] + miny[2] + minz[2] + m[14];

					OrientedBoundingBox[2].x = maxx[0] + maxy[0] + minz[0] + m[12];
					OrientedBoundingBox[2].y = maxx[1] + maxy[1] + minz[1] + m[13];
					OrientedBoundingBox[2].z = maxx[2] + maxy[2] + minz[2] + m[14];

					OrientedBoundingBox[3].x = minx[0] + maxy[0] + minz[0] + m[12];
					OrientedBoundingBox[3].y = minx[1] + maxy[1] + minz[1] + m[13];
					OrientedBoundingBox[3].z = minx[2] + maxy[2] + minz[2] + m[14];

					OrientedBoundingBox[4].x = minx[0] + miny[0] + maxz[0] + m[12];
					OrientedBoundingBox[4].y = minx[1] + miny[1] + maxz[1] + m[13];
					OrientedBoundingBox[4].z = minx[2] + miny[2] + maxz[2] + m[14];

					OrientedBoundingBox[5].x = maxx[0] + miny[0] + maxz[0] + m[12];
					OrientedBoundingBox[5].y = maxx[1] + miny[1] + maxz[1] + m[13];
					OrientedBoundingBox[5].z = maxx[2] + miny[2] + maxz[2] + m[14];

					OrientedBoundingBox[6].x = maxx[0] + maxy[0] + maxz[0] + m[12];
					OrientedBoundingBox[6].y = maxx[1] + maxy[1] + maxz[1] + m[13];
					OrientedBoundingBox[6].z = maxx[2] + maxy[2] + maxz[2] + m[14];

					OrientedBoundingBox[7].x = minx[0] + maxy[0] + maxz[0] + m[12];
					OrientedBoundingBox[7].y = minx[1] + maxy[1] + maxz[1] + m[13];
					OrientedBoundingBox[7].z = minx[2] + maxy[2] + maxz[2] + m[14];

					// compute axis aligned bounding box
					// the bounding box is computed searching
					// for the nearest and farthest vertices
					// in the oriented bounding box
					// accordint to vertex ordering, axis are :
					// 0-1 x axis
					// 0-3 y axis
					// 0-4 z axis

					// sets large values for lowest vertex

					AlignedBoundingBox[0].x = FLT_MAX;
					AlignedBoundingBox[0].y = FLT_MAX;
					AlignedBoundingBox[0].z = FLT_MAX;

					// check for lowest x

					if (OrientedBoundingBox[0].x < AlignedBoundingBox[0].x) AlignedBoundingBox[0].x = OrientedBoundingBox[0].x;
					if (OrientedBoundingBox[1].x < AlignedBoundingBox[0].x) AlignedBoundingBox[0].x = OrientedBoundingBox[1].x;
					if (OrientedBoundingBox[2].x < AlignedBoundingBox[0].x) AlignedBoundingBox[0].x = OrientedBoundingBox[2].x;
					if (OrientedBoundingBox[3].x < AlignedBoundingBox[0].x) AlignedBoundingBox[0].x = OrientedBoundingBox[3].x;
					if (OrientedBoundingBox[4].x < AlignedBoundingBox[0].x) AlignedBoundingBox[0].x = OrientedBoundingBox[4].x;
					if (OrientedBoundingBox[5].x < AlignedBoundingBox[0].x) AlignedBoundingBox[0].x = OrientedBoundingBox[5].x;
					if (OrientedBoundingBox[6].x < AlignedBoundingBox[0].x) AlignedBoundingBox[0].x = OrientedBoundingBox[6].x;
					if (OrientedBoundingBox[7].x < AlignedBoundingBox[0].x) AlignedBoundingBox[0].x = OrientedBoundingBox[7].x;

					// check for lowest y

					if (OrientedBoundingBox[0].y < AlignedBoundingBox[0].y) AlignedBoundingBox[0].y = OrientedBoundingBox[0].y;
					if (OrientedBoundingBox[1].y < AlignedBoundingBox[0].y) AlignedBoundingBox[0].y = OrientedBoundingBox[1].y;
					if (OrientedBoundingBox[2].y < AlignedBoundingBox[0].y) AlignedBoundingBox[0].y = OrientedBoundingBox[2].y;
					if (OrientedBoundingBox[3].y < AlignedBoundingBox[0].y) AlignedBoundingBox[0].y = OrientedBoundingBox[3].y;
					if (OrientedBoundingBox[4].y < AlignedBoundingBox[0].y) AlignedBoundingBox[0].y = OrientedBoundingBox[4].y;
					if (OrientedBoundingBox[5].y < AlignedBoundingBox[0].y) AlignedBoundingBox[0].y = OrientedBoundingBox[5].y;
					if (OrientedBoundingBox[6].y < AlignedBoundingBox[0].y) AlignedBoundingBox[0].y = OrientedBoundingBox[6].y;
					if (OrientedBoundingBox[7].y < AlignedBoundingBox[0].y) AlignedBoundingBox[0].y = OrientedBoundingBox[7].y;

					// check for lowest z

					if (OrientedBoundingBox[0].z < AlignedBoundingBox[0].z) AlignedBoundingBox[0].z = OrientedBoundingBox[0].z;
					if (OrientedBoundingBox[1].z < AlignedBoundingBox[0].z) AlignedBoundingBox[0].z = OrientedBoundingBox[1].z;
					if (OrientedBoundingBox[2].z < AlignedBoundingBox[0].z) AlignedBoundingBox[0].z = OrientedBoundingBox[2].z;
					if (OrientedBoundingBox[3].z < AlignedBoundingBox[0].z) AlignedBoundingBox[0].z = OrientedBoundingBox[3].z;
					if (OrientedBoundingBox[4].z < AlignedBoundingBox[0].z) AlignedBoundingBox[0].z = OrientedBoundingBox[4].z;
					if (OrientedBoundingBox[5].z < AlignedBoundingBox[0].z) AlignedBoundingBox[0].z = OrientedBoundingBox[5].z;
					if (OrientedBoundingBox[6].z < AlignedBoundingBox[0].z) AlignedBoundingBox[0].z = OrientedBoundingBox[6].z;
					if (OrientedBoundingBox[7].z < AlignedBoundingBox[0].z) AlignedBoundingBox[0].z = OrientedBoundingBox[7].z;

					// sets large values for higest vertex

					AlignedBoundingBox[7].x = -FLT_MAX;
					AlignedBoundingBox[7].y = -FLT_MAX;
					AlignedBoundingBox[7].z = -FLT_MAX;

					// check for highest x

					if (OrientedBoundingBox[0].x > AlignedBoundingBox[7].x) AlignedBoundingBox[7].x = OrientedBoundingBox[0].x;
					if (OrientedBoundingBox[1].x > AlignedBoundingBox[7].x) AlignedBoundingBox[7].x = OrientedBoundingBox[1].x;
					if (OrientedBoundingBox[2].x > AlignedBoundingBox[7].x) AlignedBoundingBox[7].x = OrientedBoundingBox[2].x;
					if (OrientedBoundingBox[3].x > AlignedBoundingBox[7].x) AlignedBoundingBox[7].x = OrientedBoundingBox[3].x;
					if (OrientedBoundingBox[4].x > AlignedBoundingBox[7].x) AlignedBoundingBox[7].x = OrientedBoundingBox[4].x;
					if (OrientedBoundingBox[5].x > AlignedBoundingBox[7].x) AlignedBoundingBox[7].x = OrientedBoundingBox[5].x;
					if (OrientedBoundingBox[6].x > AlignedBoundingBox[7].x) AlignedBoundingBox[7].x = OrientedBoundingBox[6].x;
					if (OrientedBoundingBox[7].x > AlignedBoundingBox[7].x) AlignedBoundingBox[7].x = OrientedBoundingBox[7].x;

					// check for highest y

					if (OrientedBoundingBox[0].y > AlignedBoundingBox[7].y) AlignedBoundingBox[7].y = OrientedBoundingBox[0].y;
					if (OrientedBoundingBox[1].y > AlignedBoundingBox[7].y) AlignedBoundingBox[7].y = OrientedBoundingBox[1].y;
					if (OrientedBoundingBox[2].y > AlignedBoundingBox[7].y) AlignedBoundingBox[7].y = OrientedBoundingBox[2].y;
					if (OrientedBoundingBox[3].y > AlignedBoundingBox[7].y) AlignedBoundingBox[7].y = OrientedBoundingBox[3].y;
					if (OrientedBoundingBox[4].y > AlignedBoundingBox[7].y) AlignedBoundingBox[7].y = OrientedBoundingBox[4].y;
					if (OrientedBoundingBox[5].y > AlignedBoundingBox[7].y) AlignedBoundingBox[7].y = OrientedBoundingBox[5].y;
					if (OrientedBoundingBox[6].y > AlignedBoundingBox[7].y) AlignedBoundingBox[7].y = OrientedBoundingBox[6].y;
					if (OrientedBoundingBox[7].y > AlignedBoundingBox[7].y) AlignedBoundingBox[7].y = OrientedBoundingBox[7].y;

					// check for highest z

					if (OrientedBoundingBox[0].z > AlignedBoundingBox[7].z) AlignedBoundingBox[7].z = OrientedBoundingBox[0].z;
					if (OrientedBoundingBox[1].z > AlignedBoundingBox[7].z) AlignedBoundingBox[7].z = OrientedBoundingBox[1].z;
					if (OrientedBoundingBox[2].z > AlignedBoundingBox[7].z) AlignedBoundingBox[7].z = OrientedBoundingBox[2].z;
					if (OrientedBoundingBox[3].z > AlignedBoundingBox[7].z) AlignedBoundingBox[7].z = OrientedBoundingBox[3].z;
					if (OrientedBoundingBox[4].z > AlignedBoundingBox[7].z) AlignedBoundingBox[7].z = OrientedBoundingBox[4].z;
					if (OrientedBoundingBox[5].z > AlignedBoundingBox[7].z) AlignedBoundingBox[7].z = OrientedBoundingBox[5].z;
					if (OrientedBoundingBox[6].z > AlignedBoundingBox[7].z) AlignedBoundingBox[7].z = OrientedBoundingBox[6].z;
					if (OrientedBoundingBox[7].z > AlignedBoundingBox[7].z) AlignedBoundingBox[7].z = OrientedBoundingBox[7].z;

					// create models's axis aligned bounding box
					// bounding box's extreme are stored in
					// 0,1,2,3 for the minimum vertex and
					// 28,29,30,31 for the maximum vertex 
					// note that the vertex is expressed in 
					// x,y,z,w componentswhere the w component
					// is set to 1 ( homogeneous coordinates )

					AlignedBoundingBox[1].x = AlignedBoundingBox[7].x;
					AlignedBoundingBox[1].y = AlignedBoundingBox[0].y;
					AlignedBoundingBox[1].z = AlignedBoundingBox[0].z;

					AlignedBoundingBox[2].x = AlignedBoundingBox[7].x;
					AlignedBoundingBox[2].y = AlignedBoundingBox[7].y;
					AlignedBoundingBox[2].z = AlignedBoundingBox[0].z;

					AlignedBoundingBox[3].x = AlignedBoundingBox[0].x;
					AlignedBoundingBox[3].y = AlignedBoundingBox[7].y;
					AlignedBoundingBox[3].z = AlignedBoundingBox[0].z;

					AlignedBoundingBox[4].x = AlignedBoundingBox[0].x;
					AlignedBoundingBox[4].y = AlignedBoundingBox[0].y;
					AlignedBoundingBox[4].z = AlignedBoundingBox[7].z;

					AlignedBoundingBox[5].x = AlignedBoundingBox[7].x;
					AlignedBoundingBox[5].y = AlignedBoundingBox[0].y;
					AlignedBoundingBox[5].z = AlignedBoundingBox[7].z;

					AlignedBoundingBox[6].x = AlignedBoundingBox[0].x;
					AlignedBoundingBox[6].y = AlignedBoundingBox[7].y;
					AlignedBoundingBox[6].z = AlignedBoundingBox[7].z;

					// compute center for axis aligned bounding box

					BoundingBoxCenter.x = (AlignedBoundingBox[7].x + AlignedBoundingBox[0].x)*0.5f;
					BoundingBoxCenter.y = (AlignedBoundingBox[7].y + AlignedBoundingBox[0].y)*0.5f;
					BoundingBoxCenter.z = (AlignedBoundingBox[7].z + AlignedBoundingBox[0].z)*0.5f;

					// compute half extents for axis aligned bounding box

					BoundingBoxExtents.x = (AlignedBoundingBox[7].x - AlignedBoundingBox[0].x);
					BoundingBoxExtents.y = (AlignedBoundingBox[7].y - AlignedBoundingBox[0].y);
					BoundingBoxExtents.z = (AlignedBoundingBox[7].z - AlignedBoundingBox[0].z);

					// compute half extents for axis aligned bounding box

					BoundingBoxHalfExtents.x = BoundingBoxExtents.x*0.5f;
					BoundingBoxHalfExtents.y = BoundingBoxExtents.y*0.5f;
					BoundingBoxHalfExtents.z = BoundingBoxExtents.z*0.5f;

					// compute bounding sphere

					Radius = sqrtf(BoundingBoxHalfExtents.x*BoundingBoxHalfExtents.x +
								   BoundingBoxHalfExtents.y*BoundingBoxHalfExtents.y +
								   BoundingBoxHalfExtents.z*BoundingBoxHalfExtents.z);
							
				}
				
				// ---------------------------------------------------------------
				// vertex ,normal and color adding

				vml::meshes::Vertex3d AddVertex(const glm::vec3 &p,
												const glm::vec3 &n = glm::vec3(0, 0, 0),
												const glm::vec2 &uv = glm::vec2(0, 0),
												const glm::vec4 &c = glm::vec4(1, 1, 1, 1))
				{
					vml::meshes::Vertex3d NewVertex;
					NewVertex.Pos[0] = p.x;
					NewVertex.Pos[1] = p.y;
					NewVertex.Pos[2] = p.z;
					NewVertex.Pos[3] = 1.0f;
					NewVertex.Normal[0] = n.x;
					NewVertex.Normal[1] = n.y;
					NewVertex.Normal[2] = n.z;
					NewVertex.UV[0] = uv.x;
					NewVertex.UV[1] = uv.y;
					NewVertex.Color[0] = c.r;
					NewVertex.Color[1] = c.g;
					NewVertex.Color[2] = c.b;
					NewVertex.Color[3] = c.w;
					VertexArray.emplace_back(NewVertex);
					return NewVertex;
				}

				// -------------------------------------------------------------------

				void ModifyVertexPosition(const int pos,const glm::vec3 &p)
				{
					VertexArray[pos].Pos[0] = p.x;
					VertexArray[pos].Pos[1] = p.y;
					VertexArray[pos].Pos[2] = p.z;
					VertexArray[pos].Pos[3] = 1.0f;
				}

				// -------------------------------------------------------------------

				void ModifyVertexColor(const int pos, const glm::vec4 &c)
				{
					VertexArray[pos].Color[0] = c.r;
					VertexArray[pos].Color[1] = c.g;
					VertexArray[pos].Color[2] = c.b;
					VertexArray[pos].Color[3] = c.w;
				}

				// -------------------------------------------------------------------

				void ModifyVertexUV(const int pos,const glm::vec2 &uv = glm::vec2(0, 0))
				{
					VertexArray[pos].UV[0] = uv.x;
					VertexArray[pos].UV[1] = uv.y;
				}

				// -------------------------------------------------------------------

				void ModifyVertexNormal(const int pos,const glm::vec3 &n)
				{
					VertexArray[pos].Normal[0] = n.x;
					VertexArray[pos].Normal[1] = n.y;
					VertexArray[pos].Normal[2] = n.z;
				}

				// -------------------------------------------------------------------
				// 

				void Begin(const std::string &screenname, const std::string &texturename)
				{
					if (screenname.size() == 0)
						vml::os::Error("Overlays: Resource name cannot be null");
					if (texturename.size() == 0)
						vml::os::Error("Overlays: Resource texture name cannot be null");

					if (VAOid) { glDeleteVertexArrays(1, &VAOid); VAOid = 0; }
					if (IndexBufferObject) { glDeleteBuffers(1, &IndexBufferObject); IndexBufferObject = 0; }
					if (VertexBufferObject) { glDeleteBuffers(1, &VertexBufferObject); VertexBufferObject = 0; }

					VAOid              = 0;
					VertexBufferObject = 0;
					IndexBufferObject  = 0;

					M   = glm::mat4(1.0f);
					N   = glm::mat3(1.0f);
					V   = glm::mat4(1.0f);
					MV  = glm::mat4(1.0f);
					MVP = glm::mat4(1.0f);

					ScreenName = vml::strings::StringUtils::TrimAndLower(screenname);
					ResourceFileName = vml::strings::StringUtils::TrimAndLower(texturename);

					Texture = vml::TextureStore->Load(ResourceFileName);

					VertexArray.clear();
					SurfaceIndices.clear();
				}

				// ---------------------------------------------------------------
				//

				void End()
				{
					if (VertexArray.size() == 0 || SurfaceIndices.size() == 0)
						vml::os::Error("Overlays: cannot create vaoid");

					// compue metrics

					ComputeMetrics();

					// Create the VAO

					glGenVertexArrays(1, &VAOid);
					glBindVertexArray(VAOid);

					// Create the Vertex Buffer Object 

					glGenBuffers(1, &VertexBufferObject);
					glBindBuffer(GL_ARRAY_BUFFER, VertexBufferObject);
					glBufferData(GL_ARRAY_BUFFER, VertexArray.size() * sizeof(vml::meshes::Vertex3d), &VertexArray[0], GL_STATIC_DRAW);

					// Create the Index Buffer Object 

					glGenBuffers(1, &IndexBufferObject);
					glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, IndexBufferObject);
					glBufferData(GL_ELEMENT_ARRAY_BUFFER, SurfaceIndices.size() * sizeof(GLuint), &SurfaceIndices[0], GL_STATIC_DRAW);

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

					vml::shaders::GlShaderProgram *shader = vml::ShaderStore->TextureShaderAlpha;

					ShaderProgram = shader->GetID();
					ViewMatrixLocation = shader->GetViewMatrixLocation();
					ProjectionMatrixLocation = shader->GetProjectionMatrixLocation();
					ModelMatrixLocation = shader->GetModelMatrixLocation();
					NormalMatrixLocation = shader->GetNormalMatrixLocation();
					ModelViewMatrixLocation = shader->GetModelViewMatrixLocation();
					ModelViewProjectionMatrixLocation = shader->GetModelViewProjectionMatrixLocation();

				}

				// ---------------------------------------------------------------
				//

				void Draw(vml::views::View *view)
				{
					if (view == nullptr)
						vml::os::Error("Null matrix cam for sphere rendering");

					int result = vml::views::frustum3d::TestAABBox(view->GetFrustumPlanes(), BoundingBoxCenter, BoundingBoxHalfExtents);

					//	if ( result == 1 ) vml::DebugRender.DrawAABBox(AlignedBoundingBox[0], AlignedBoundingBox[7], vml::colors::Green, view, false);
					//	if ( result == 2 ) vml::DebugRender.DrawAABBox(AlignedBoundingBox[0], AlignedBoundingBox[7], vml::colors::Yellow, view, false);

					if (result == 0)
						return;

					// draw 

					glUseProgram(ShaderProgram);
					glUniformMatrix4fv(ViewMatrixLocation, 1, GL_FALSE, view->GetVptr());
					glUniformMatrix4fv(ProjectionMatrixLocation, 1, GL_FALSE, view->GetPptr());
					glUniformMatrix4fv(ModelMatrixLocation, 1, GL_FALSE, glm::value_ptr(M));
					glUniformMatrix4fv(NormalMatrixLocation, 1, GL_FALSE, glm::value_ptr(N));
					glUniformMatrix4fv(ModelViewMatrixLocation, 1, GL_FALSE, glm::value_ptr(MV));
					glUniformMatrix4fv(ModelViewProjectionMatrixLocation, 1, GL_FALSE, glm::value_ptr(MVP));

					glEnable(GL_TEXTURE_2D);

					glActiveTexture(GL_TEXTURE0);

					glBindTexture(GL_TEXTURE_2D, Texture->GetID());
					glBindVertexArray(VAOid);

					glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
					glDisable(GL_CULL_FACE);
					glEnable(GL_BLEND);

					if (!DisableDepth)
						glDisable(GL_DEPTH_TEST);
					else
						glEnable(GL_DEPTH_TEST);

					if (!Opaque)
						glBlendFunc(GL_SRC_ALPHA, GL_ONE);
					else
						glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

					glDepthMask(GL_FALSE);

					glDrawElements(GL_TRIANGLES, SurfaceIndices.size(), GL_UNSIGNED_INT, 0);

					glDepthMask(GL_TRUE);

					if (!DisableDepth)
						glEnable(GL_DEPTH_TEST);
				
					glEnable(GL_CULL_FACE);
					glDisable(GL_BLEND);
					glDisable(GL_TEXTURE_2D);

					glBindTexture(GL_TEXTURE_2D, 0);
					glBindVertexArray(0);
					glBindBuffer(GL_ARRAY_BUFFER, 0);
					glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
					glUseProgram(0);

				}

				// ---------------------------------------------------------------
				//

				void AttachModel(vml::models::Model3d *model)
				{
					AttachedModel = model;
				}

				// ---------------------------------------------------
				// ctor / dtor

				EffectOverlay()
				{
					VAOid              = 0;
					VertexBufferObject = 0;
					IndexBufferObject  = 0;
					AttachedModel      = nullptr;
					Texture            = nullptr;
					Visible            = true;
					UsePivot		   = false;
					DisableDepth	   = true;
					Opaque			   = false;
					Scaling			   = glm::vec3(1, 1, 1);
					Position		   = glm::vec3(0, 0, 0);
					Rotation		   = glm::vec3(0, 0, 0);
					OptM			   = glm::mat4(1, 0, 0, 0,
												   0, 1, 0, 0,
												   0, 0, 1, 0,
												   0, 0, 0, 1);
					M   = glm::mat4(1.0f);
					N   = glm::mat3(1.0f);
					V   = glm::mat4(1.0f);
					MV  = glm::mat4(1.0f);
					MVP = glm::mat4(1.0f);

					Radius                 = 0;
					BoundingBoxMin         = glm::vec3(0, 0, 0);
					BoundingBoxMax         = glm::vec3(0, 0, 0);
					BoundingBoxExtents     = glm::vec3(0, 0, 0);
					BoundingBoxHalfExtents = glm::vec3(0, 0, 0);
					BoundingBoxCenter      = glm::vec3(0, 0, 0);

					OrientedBoundingBox[0] = glm::vec3(0, 0, 0);
					OrientedBoundingBox[1] = glm::vec3(0, 0, 0);
					OrientedBoundingBox[2] = glm::vec3(0, 0, 0);
					OrientedBoundingBox[3] = glm::vec3(0, 0, 0);
					OrientedBoundingBox[4] = glm::vec3(0, 0, 0);
					OrientedBoundingBox[5] = glm::vec3(0, 0, 0);
					OrientedBoundingBox[6] = glm::vec3(0, 0, 0);
					OrientedBoundingBox[7] = glm::vec3(0, 0, 0);

					AlignedBoundingBox[0] = glm::vec3(0, 0, 0);
					AlignedBoundingBox[1] = glm::vec3(0, 0, 0);
					AlignedBoundingBox[2] = glm::vec3(0, 0, 0);
					AlignedBoundingBox[3] = glm::vec3(0, 0, 0);
					AlignedBoundingBox[4] = glm::vec3(0, 0, 0);
					AlignedBoundingBox[5] = glm::vec3(0, 0, 0);
					AlignedBoundingBox[6] = glm::vec3(0, 0, 0);
					AlignedBoundingBox[7] = glm::vec3(0, 0, 0);
				}

				virtual ~EffectOverlay()
				{
					if (VAOid) { glDeleteVertexArrays(1, &VAOid); VAOid = 0; }
					if (IndexBufferObject) { glDeleteBuffers(1, &IndexBufferObject); IndexBufferObject = 0; }
					if (VertexBufferObject) { glDeleteBuffers(1, &VertexBufferObject); VertexBufferObject = 0; }
					
					// updates resource filename with full path
					
					vml::TextureStore->UnLoad(Paths.GetDir("textures\\") + ResourceFileName);
				}

		};
	}
}
