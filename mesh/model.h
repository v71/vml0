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

namespace vml
{

	namespace models
	{
		///////////////////////////////////////////////////////////////////////////
		// model component ( object part ) class

		class Model3d  
		{
			
			private:

				 static const unsigned int MAX_TEXURES_NUM = 64;

				 // ---------------------------------------------------------------------
				 //  private data

				std::string							       ScreenName;					// Screenname for this model
				unsigned int						       Flags;						// Bitfield used to store flags
				glm::bvec3							       LockPos;						// Flags to lock position
				glm::bvec3							       LockAngle;					// Flags to lock rotation axis
				glm::bvec3								   LockScale;					// Flags to lock scaling axis
				std::vector<vml::meshes::Mesh3d*>		   Meshes;						// Mesh pointer
				vml::shaders::GlShaderProgram			  *Shader;						// Shader 
				Model3d									  *Parent;						// parent to which the model belongs
				std::string								   ObjectType;					// asset type
				int										   NestingLevel;				// models nesting level
				glm::vec3								   BoundingBoxCenter;			// center for this model
				glm::vec3								   BoundingBoxExtents;			// tranformed Bounding box dimensions, width, height,depth
				glm::vec3								   BoundingBoxHalfExtents;		// transformedbounding box extents, vector from min to max vertex position divided by 2
				float									   Radius;						// Radius
				glm::vec3								   OldDir;
				glm::vec3								   Dir;
				size_t									   TexturesCount;
				vml::textures::Texture					  *Textures[MAX_TEXURES_NUM];	// max number of textures supported by a model
				int										   CurrentMesh;

				// ---------------------------------------------------------------
				// copy constructor is private
				// no copies allowed 
			
				Model3d(Model3d &model3d)
				{
				}

				// ---------------------------------------------------------------
				// overload operator is private, 
				// no copies allowed since classes
				// are referenced

				Model3d &operator = (Model3d &model3d)
				{
					return *this;
				}

				// ---------------------------------------------------------------
				// remove mesh if uniqe , if mesh is still in use, the 
				// resource manager waits until no more models use it.

				void ReleaseAll()
				{
					// release attached mesh(es)
				
					for ( size_t i=0; i<Meshes.size(); ++i)
						vml::MeshStore->UnLoad(Meshes[i]->GetResourceFileName());	   
				
					// da testare 
					for (size_t i = 0; i < Meshes.size(); ++i)
						Meshes[i] = nullptr;

					// release attaached shader

					if (Shader) 
					{
						vml::ShaderStore->UnLoad(Shader->GetResourceFileName()); 
						Shader = nullptr; 
					}
				
					// release attached texturs

					if (TexturesCount>0)
					{
						for (size_t i = 0; i < TexturesCount; ++i)
							vml::TextureStore->UnLoad(Textures[i]->GetResourceFileName());
						for (size_t i = 0; i < MAX_TEXURES_NUM; ++i) Textures[i] = nullptr;
						TexturesCount = 0;
					}
				
				}

				// ---------------------------------------------------------------
				// compute exact scaled bounding box
				
				void ComputeBoundingBox(vml::meshes::Mesh3d *mesh)
				{

					const glm::vec3 &Min = mesh->GetBoundingBoxMin();
					const glm::vec3 &Max = mesh->GetBoundingBoxMax();

					// just multiply mesh's bounding box by scaling factors

					glm::vec3 BoundingBoxMin;
					glm::vec3 BoundingBoxMax;

					BoundingBoxMin.x = Min.x * Scaling.x;
					BoundingBoxMin.y = Min.y * Scaling.y;
					BoundingBoxMin.z = Min.z * Scaling.z;

					BoundingBoxMax.x = Max.x * Scaling.x;
					BoundingBoxMax.y = Max.y * Scaling.y;
					BoundingBoxMax.z = Max.z * Scaling.z;

					// compute center

					BoundingBoxCenter.x = (BoundingBoxMax.x + BoundingBoxMin.x)*0.5f;
					BoundingBoxCenter.y = (BoundingBoxMax.y + BoundingBoxMin.y)*0.5f;
					BoundingBoxCenter.z = (BoundingBoxMax.z + BoundingBoxMin.z)*0.5f;

					// compute bounding box extents , vector from min to max vertex positions
					// halved by two because of frustum computations
				
					BoundingBoxExtents.x = (BoundingBoxMax.x - BoundingBoxMin.x);
					BoundingBoxExtents.y = (BoundingBoxMax.y - BoundingBoxMin.y);
					BoundingBoxExtents.z = (BoundingBoxMax.z - BoundingBoxMin.z);

					// compute bounding box dimensions

					BoundingBoxHalfExtents.x = BoundingBoxExtents.x*0.5f;
					BoundingBoxHalfExtents.y = BoundingBoxExtents.y*0.5f;
					BoundingBoxHalfExtents.z = BoundingBoxExtents.z*0.5f;

					// compute bounding sphere

					Radius = 2.0f*sqrtf(BoundingBoxHalfExtents.x*BoundingBoxHalfExtents.x +
									    BoundingBoxHalfExtents.y*BoundingBoxHalfExtents.y +
									    BoundingBoxHalfExtents.z*BoundingBoxHalfExtents.z);
				}
				
			public:
		
				std::vector<Model3d*>		  Child;						// child nodes
				glm::vec3					  OrientedBoundingBox[8];		// oriented bounding box vertices
				glm::vec3					  AlignedBoundingBox[8];		// aligned bounding box vertices
				glm::vec3					  OrientedBoundingBoxMetrics;	// orientedboundingbox actual metrics ( width , height, depth )
				glm::mat4					  M;							// model matrix
				glm::mat4					  MV;							// model * view matrix
				glm::mat4					  MVP;							// model * view * projection matrix
				glm::mat3					  NV;							// viewnormal matrix
				std::string					  FullPathScreenName;			// full path screenname for this object
				glm::vec3					  Forward;						// Forward vector
				glm::vec3					  Right;						// Right vector
				glm::vec3					  Up;							// Up vector
				vml::lighttype::GlPBRMaterial PBRMaterial;
				glm::quat					  Quaternion;

				// da rendere private

				glm::vec3					  Position;						// position vector
				glm::vec3					  Rotation;						// rotational angles
				glm::vec3					  Scaling;						// scaling vector
				glm::vec3					  OldRotation;					// old rotation position , used for deltas
				glm::vec3					  OldScaling;					// old scaling position , used for deltas
				glm::vec3					  OldPosition;					// old vector position , used for deltas

				// ---------------------------------------------------------------
				// ---------------------------------------------------------------
				// ---------------------------------------------------------------
				// ---------------------------------------------------------------
				// object flags

				// ---------------------------------------------------------------
				// render status for debug rendering

				static const unsigned int	RENDER_WIRE			= vml::bits32::BIT0;
				static const unsigned int	RENDER_SOLID		= vml::bits32::BIT1;

				// ---------------------------------------------------------------
				// draw bounding box flag

				static const unsigned int	DRAW_AABBOX			= vml::bits32::BIT2;
				static const unsigned int	DRAW_AOBBOX			= vml::bits32::BIT3;
				static const unsigned int   DRAW_BSPHERE		= vml::bits32::BIT4;
				static const unsigned int   DRAW_REFSYSTEM		= vml::bits32::BIT5;

				// ---------------------------------------------------------------
				// specify rotation transformation
				
				static const unsigned int	QUATERNIONS			= vml::bits32::BIT6;		
				static const unsigned int	EULER				= vml::bits32::BIT7;
				static const unsigned int	POLAR				= vml::bits32::BIT8;
				static const unsigned int	CUSTOM			    = vml::bits32::BIT22;

				// ---------------------------------------------------------------
				// frustum culling flags

				static const unsigned int	FRUSTUM_OUT			=  vml::bits32::BIT9;
				static const unsigned int	FRUSTUM_IN			=  vml::bits32::BIT10;
				static const unsigned int	FRUSTUM_INTERSECTED =  vml::bits32::BIT11;
				
				// ---------------------------------------------------------------------
				// internal flags

				static const unsigned int 	INVISIBLE			= vml::bits32::BIT12;
	
				// ---------------------------------------------------------------------
				// debugging flags

				static const unsigned int 	HOVERED				= vml::bits32::BIT20;
				static const unsigned int	SELECTED			= vml::bits32::BIT21;

				// ---------------------------------------------------------------
				// ---------------------------------------------------------------
				// ---------------------------------------------------------------
				// ---------------------------------------------------------------
				// Object parameters functions 

				// Gets model screenname
				
				const std::string &GetScreenName() const 
				{
					return ScreenName; 
				}									
				
				// Gets model full path name

				const std::string &GetFullPathScreenName() const 
				{
					return FullPathScreenName; 
				}							

				// Get object type

				const std::string &GetObjectType() const 
				{
					return ObjectType; 
				}

				// Gets parent model

				Model3d *GetParent() const 
				{
					return Parent; 
				}

				// Gets Child model at position

				Model3d *GetChild(size_t pos) const 
				{
					return *(Child.begin() + pos); 
				}

				// Gets model shared mesh

				vml::meshes::Mesh3d *GetCurrentMesh() const 
				{
					return Meshes[CurrentMesh];	
				}

				// Gets number of child models

				size_t GetChildCount() const 
				{
					return Child.size(); 
				}

				// gets nesting level

				unsigned int GetNestingLevel() const
				{
					return NestingLevel;
				}

				// Get flag bitfield

				unsigned int GetFlags() const 
				{
					return Flags; 
				}
			
				// Return true if model is a root model

				bool IsRoot() const 
				{
					return ((Parent == nullptr) ? true : false); 
				}		
				
				// Return true if model has a shader attacched

				bool HasShader() const 
				{
					return Shader != nullptr; 
				}							
				
				bool HasTextures() const
				{
					return TexturesCount > 0;
				}

				// Return if model is a leaf object ( no children )

				bool IsLeaf() const 
				{
					return Child.size() == 0; 
				}							
				
				// Gets Child model given screenname

				vml::models::Model3d *GetChild(const std::string &childname) const					
				{
					if (childname.empty())
						vml::os::Error("Model3d : Null name is not allowed");
					for (size_t i = 0; i < Child.size(); ++i)
						if (Child[i]->GetScreenName() == childname) return Child[i];
					return nullptr;
				}

				vml::textures::Texture *GetTexture(int id) const
				{
					if (id < 0 || id >= TexturesCount)
						vml::os::Error("Model3d : texture count of of range");
					return Textures[id];
				}

				// Sets model full path name

				void SetScreenName(const std::string &screenname) 
				{
					ScreenName = screenname; 
				}	

				// Sets model's parent

				void SetParent(Model3d *parent)												
				{
					if (!parent)
						vml::os::Error("Model3d : Cannot assign null parent");
					Parent = parent;
					NestingLevel = Parent->NestingLevel + 1;
				}

				// ---------------------------------------------------------------
				// ---------------------------------------------------------------
				// ---------------------------------------------------------------
				// ---------------------------------------------------------------
				// Positioning getter functions

				// Get model position vector

				const glm::vec3 &GetPosition() const 
				{
					return Position; 
				}				
				
				// Get a boolean vector indicating which axis is locked

				const glm::bvec3 &GetLockPosition() const 
				{
					return LockPos; 
				}				
				
				// Get x axis position

				float GetPosX() const 
				{
					return Position.x; 
				}			
				
				// Get y axis position

				float GetPosY() const 
				{
					return Position.y; 
				}			
				
				// Get z axis position

				float GetPosZ() const 
				{
					return Position.z; 
				}			
				
				// Get a boolean value indicating that x axis position is locked

				bool IsPosXLocked() const 
				{
					return LockPos.x; 
				}				
				
				// Get a boolean value indicating that y axis position is locked

				bool IsPosYLocked() const 
				{
					return LockPos.y; 
				}				
				
				// Get a boolean value indicating that z axis position is locked

				bool IsPosZLocked() const 
				{
					return LockPos.z; 
				}				
				
				// Lock model into x position

				void LockPositionX()					  
				{
					LockPos.x = true; 
				}				
				
				// Lock model into y position

				void LockPositionY()					  
				{
					LockPos.y = true; 
				}				
				
				// Lock model into z position

				void LockPositionZ()					  
				{
					LockPos.z = true; 
				}				
				
				// Unlock x positions

				void UnlockPositionX()					  
				{
					LockPos.x = false; 
				}			
				
				// Unlock y positions

				void UnlockPositionY()
				{	
					LockPos.y = false; 
				}			
				
				// Unlock z positions

				void UnlockPositionZ()
				{
					LockPos.z = false; 
				}			

				// Return a boolean value indicating that all positions are locked

				bool IsPosLocked() const 
				{
					if (LockPos.x && LockPos.y && LockPos.z) return true; 
					return false; 
				}

				// Lock position vector

				void LockPosition()															
				{
					// cannot lock position for root model

					if (Parent == nullptr)
						return;

					// else lock postion

					LockPos.x = true;
					LockPos.y = true;
					LockPos.z = true;
				}

				// Unlock position vector

				void UnlockPosition()
				{
					LockPos.x = false;
					LockPos.y = false;
					LockPos.z = false;
				}

				// Move object to position displacement

				void Move(const glm::vec3 &disp)											
				{
					OldDir = Position;
					if (!LockPos.x) Position.x += disp.x;
					if (!LockPos.y) Position.y += disp.y;
					if (!LockPos.z) Position.z += disp.z;
					Dir = Position - OldDir;
				}

				// Move object to position displacement

				void Move(float dx, float dy, float dz)										
				{
					OldDir = Position;
					if (!LockPos.x) Position.x += dx;
					if (!LockPos.y) Position.y += dy;
					if (!LockPos.z) Position.z += dz;
					Dir = Position - OldDir;
				}

				// Move object x to position displacement x

				void MoveX(const float dx) 
				{
					OldDir = Position;
					if (!LockPos.x) Position.x += dx; 
					Dir = Position - OldDir;
				}				
				
				// Move object y to position displacement y

				void MoveY(const float dy) 
				{
					OldDir = Position;
					if (!LockPos.y) Position.y += dy; 
					Dir = Position - OldDir;
				}				

				// Move object y to position displacement z

				void MoveZ(const float dz) 
				{
					OldDir = Position;
					if (!LockPos.z) Position.z += dz; 
					Dir = Position - OldDir;
				}

				// Set model position given a vector

				void SetPosition(const glm::vec3 &pos)										
				{
					if (!LockPos.x) Position.x = pos.x;
					if (!LockPos.y) Position.y = pos.y;
					if (!LockPos.z) Position.z = pos.z;
					OldPosition = Position;
					OldDir = glm::vec3(0, 0, 0);
					Dir = glm::vec3(0, 0, 0);
				}

				// Set model position given x,y,z floats				
				
				void SetPosition(float px, float py, float pz)								
				{
					if (!LockPos.x) Position.x = px;
					if (!LockPos.y) Position.y = py;
					if (!LockPos.z) Position.z = pz;
					OldPosition = Position;
					OldDir = glm::vec3(0, 0, 0);
					Dir = glm::vec3(0, 0, 0);
				}

				// Set model position x 

				void SetPositionX(float px)													
				{
					if (!LockPos.x) Position.x = px;
					OldPosition.x = Position.x;
					OldDir = glm::vec3(0, 0, 0);
					Dir = glm::vec3(0, 0, 0);
				}

				// Set model position x 

				void SetPositionY(float py)													
				{
					if (!LockPos.y) Position.y = py;
					OldPosition.y = Position.y;
					OldDir = glm::vec3(0, 0, 0);
					Dir = glm::vec3(0, 0, 0);
				}

				// Set model position x 

				void SetPositionZ(float pz)													
				{
					if (!LockPos.z) Position.z = pz;
					OldDir = glm::vec3(0, 0, 0);
					Dir = glm::vec3(0, 0, 0);
				}

				// Reset model position 

				void ResetPosition()														
				{
					Position = OldPosition;
					OldDir = glm::vec3(0, 0, 0);
					Dir = glm::vec3(0, 0, 0);
				}

				// Get old position
				
				const glm::vec3 &GetOldPosition() const 									
				{
					return OldPosition; 
				}

				// ---------------------------------------------------------------
				// ---------------------------------------------------------------
				// ---------------------------------------------------------------
				// ---------------------------------------------------------------
				// Model scaling functions

				// Scale model by a scaling vector

				void Scale(const glm::vec3 &scale)
				{
					if (!LockScale.x) Scaling.x *= scale.x;
					if (!LockScale.y) Scaling.y *= scale.y;
					if (!LockScale.z) Scaling.z *= scale.z;
					ComputeBoundingBox(Meshes[CurrentMesh]);
				}
				// Get a boolean vector indicating which axis is locked

				const glm::bvec3 &GetLockScaling() const
				{
					return LockScale;
				}

				// Scale model by 3 factors

				void Scale(float sx, float sy, float sz)
				{
					if (!LockScale.x) Scaling.x *= sx;
					if (!LockScale.y) Scaling.y *= sy;
					if (!LockScale.z) Scaling.z *= sz;
					ComputeBoundingBox(Meshes[CurrentMesh]);
				}

				// Scale model uniformely

				void Scale(float scale)
				{
					if (!LockScale.x) Scaling.x *= scale;
					if (!LockScale.y) Scaling.y *= scale;
					if (!LockScale.z) Scaling.z *= scale;
					ComputeBoundingBox(Meshes[CurrentMesh]);
				}

				// Get a boolean value indicating that x axis position is locked

				bool IsScaleXLocked() const
				{
					return LockScale.x;
				}

				// Get a boolean value indicating that y axis position is locked

				bool IsScaleYLocked() const
				{
					return LockScale.y;
				}

				// Get a boolean value indicating that z axis position is locked

				bool IsScaleZLocked() const
				{
					return LockScale.z;
				}

				// Lock model into x position

				void LockScaleX()
				{
					LockScale.x = true;
				}

				// Lock model into y position

				void LockScaleY()
				{
					LockScale.y = true;
				}

				// Lock model into z position

				void LockScaleZ()
				{
					LockScale.z = true;
				}

				// Unlock x positions

				void UnlockScaleX()
				{
					LockScale.x = false;
				}

				// Unlock y positions

				void UnlockScaleY()
				{
					LockScale.y = false;
				}

				// Unlock z positions

				void UnlockScaleZ()
				{
					LockScale.z = false;
				}

				// Return a boolean value indicating that all positions are locked

				bool IsScaleocked() const
				{
					if (LockScale.x && LockScale.y && LockScale.z) return true;
					return false;
				}

				// Lock position vector

				void LockScaling()
				{
					LockScale.x = true;
					LockScale.y = true;
					LockScale.z = true;
				}

				// Unlock position vector

				void UnlockScaling()
				{
					LockScale.x = false;
					LockScale.y = false;
					LockScale.z = false;
				}

				// Resets model scale

				void ResetScaling()
				{
					Scaling = OldScaling;
				}

				// Get scaling vector

				const glm::vec3 &GetScaling() const
				{
					return Scaling;
				}

				// Get old scaling

				const glm::vec3 &GetOldScaling() const
				{
					return OldScaling;
				}

				float GetLargestScaling()
				{
					float smax = -FLT_MAX;
					if (Scaling.x > smax) smax = Scaling.x;
					if (Scaling.y > smax) smax = Scaling.y;
					if (Scaling.z > smax) smax = Scaling.z;
					return smax;
				}

				float GetSmallestScaling()
				{
					float smax = FLT_MAX;
					if (Scaling.x < smax) smax = Scaling.x;
					if (Scaling.y < smax) smax = Scaling.y;
					if (Scaling.z < smax) smax = Scaling.z;
					return smax;
				}

				// ---------------------------------------------------------------
				// ---------------------------------------------------------------
				// ---------------------------------------------------------------
				// ---------------------------------------------------------------
				// Rotation functions setters

				// Rotate model if its not restricted to angular limits

				void SetAngles(const glm::vec3 &angles)										
				{
					Rotation = angles * vml::math::DEGTORAD;
				}

				// Rotate model 

				void SetAngles(float yaw, float pitch, float roll)						
				{
					Rotation.x = yaw   * vml::math::DEGTORAD;
					Rotation.y = pitch * vml::math::DEGTORAD;
					Rotation.z = roll  * vml::math::DEGTORAD;
				}

				// Single rotation around yaw axis 

				void SetYawAngle(float angle)
				{
					Rotation.x = angle * vml::math::DEGTORAD;
				} 
				
				// Single rotation around pitch axis 
				
				void SetPitchAngle(float angle)
				{ 
					Rotation.y = angle * vml::math::DEGTORAD;
				} 

				// Single rotation around roll axis 

				void SetRollAngle(float angle)
				{
					Rotation.z = angle *vml::math::DEGTORAD;
				}

				// Rotate model if its not restricted to angular limits

				void Rotate(const glm::vec3 &angles)										
				{
					if (!LockAngle.x) Rotation.x += angles.x * vml::math::DEGTORAD;
					if (!LockAngle.y) Rotation.y += angles.y * vml::math::DEGTORAD;
					if (!LockAngle.z) Rotation.z += angles.z * vml::math::DEGTORAD;
				}

				// Rotate model using euler angles if enabled

				void Rotate(float yaw, float pitch, float roll)								
				{
					if (!LockAngle.x) Rotation.x += yaw   * vml::math::DEGTORAD;
					if (!LockAngle.y) Rotation.y += pitch * vml::math::DEGTORAD;
					if (!LockAngle.z) Rotation.z += roll  * vml::math::DEGTORAD;
				}

				// Rotation around yaw axis

				void RotateYaw(float angle)													
				{
					if (!LockAngle.x) Rotation.x += angle * vml::math::DEGTORAD;
				}

				// Rotation around pitch axis

				void RotatePitch(float angle)												
				{
					if (!LockAngle.y) Rotation.y += angle * vml::math::DEGTORAD;
				}

				// Rotation around roll axis 

				void RotateRoll(float angle)												
				{
					if (!LockAngle.z) Rotation.z += angle * vml::math::DEGTORAD;
				}

				// Sets rotation mode to quaternion

				void SetQuaternionRotation()												
				{
					vml::bits32::SetToTrue(Flags, QUATERNIONS);
					vml::bits32::SetToFalse(Flags, EULER);
					vml::bits32::SetToFalse(Flags, POLAR);
					vml::bits32::SetToFalse(Flags, CUSTOM);
				}

				// Sets rotation mode to euler

				void SetEulerRotation()														
				{
					vml::bits32::SetToFalse(Flags, QUATERNIONS);
					vml::bits32::SetToTrue(Flags, EULER);
					vml::bits32::SetToFalse(Flags, POLAR);
					vml::bits32::SetToFalse(Flags, CUSTOM);
				}

				// Sets rotation mode to euler

				void SetPolarRotation()
				{
					vml::bits32::SetToFalse(Flags, QUATERNIONS);
					vml::bits32::SetToFalse(Flags, EULER);
					vml::bits32::SetToTrue(Flags, POLAR);
					vml::bits32::SetToFalse(Flags, CUSTOM);
				}

				// Sets rotation mode to euler

				void SetCustomRotation()
				{
					vml::bits32::SetToTrue(Flags, CUSTOM);
					vml::bits32::SetToFalse(Flags, QUATERNIONS);
					vml::bits32::SetToFalse(Flags, EULER);
					vml::bits32::SetToFalse(Flags, POLAR);
				}

				// Lock yaw angle from rotation

				void LockYawAngle()															
				{
					LockAngle.x = true;
				}

				// Lock pitch angle from rotation

				void LockPitchAngle()														
				{
					LockAngle.y = true;
				}

				// Lock roll angle from rotation

				void LockRollAngle()														
				{
					LockAngle.z = true;
				}

				// Lock angles 

				void LockAngles()															
				{
					LockAngle.x = true;
					LockAngle.y = true;
					LockAngle.z = true;
				}

				// Unlock yaw angle limits

				void UnlockYawAngle()														
				{
					LockAngle.x = false;
				}

				// Unlock pitch angle limit							

				void UnlockPitchAngle()														
				{
					LockAngle.y = false;
				}

				// Unlock roll angle limit

				void UnlockRollAngle()														
				{
					LockAngle.z = false;
				}

				// Reset angle rotation with initial values
				
				void ResetRotation()														
				{
					Rotation = OldRotation;
				}
				
				// Unlock angles limit

				void UnlockAngles()															
				{
					LockAngle.x = false;
					LockAngle.y = false;
					LockAngle.z = false;
				}

				// Get rotation mode

				int GetRotationMode() const 												
				{
					if (vml::bits32::Get(Flags, QUATERNIONS)) return QUATERNIONS; 
					if (vml::bits32::Get(Flags, EULER))		  return EULER;
					if (vml::bits32::Get(Flags, POLAR))		  return POLAR;
					return -1;
				}	

				// Get old position
				
				const glm::vec3 &GetOldRotation() const 									
				{
					return OldRotation; 
				}
				
				// Get model euler rotation vector

				const glm::vec3 &GetAngles() const 											
				{
					return Rotation; 
				}
				
				// GetLoackAngles flags

				const glm::bvec3 &GetLockAngles() const 
				{
					return LockAngle;  
				}															
				
				// Get yaw rotation value

				float GetYaw() const 
				{
					return Rotation.x;
				}															
				
				// Get pitch rotation value

				float GetPitch() const 
				{
					return Rotation.y;
				}															
				
				// Get roll rotation value

				float GetRoll() const 
				{
					return Rotation.z; 
				}															

				// Returns if rotation angles are locked

				bool IsRotationLocked() const 
				{
					if (LockAngle.x && LockAngle.y && LockAngle.z) return true; 
					return false; 
				}
				
				// Returns true if rotation mode is euler

				bool IsRotationModeEuler() const 
				{
					return vml::bits32::Get(Flags, EULER); 
				}										
			
				// Returns true if rotation mode is quatearnion

				bool IsRotationModeQuaternions() const 
				{
					return vml::bits32::Get(Flags, QUATERNIONS); 
				}								
			
				// Compute euler matrix
				
				void ComputeEulerMatrix()													
				{
					float scx = Scaling.x;
					float scy = Scaling.y;
					float scz = Scaling.z;

					// get angles

					float Alpha = Rotation.x;
					float Phi   = Rotation.y;
					float Theta = Rotation.z;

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

					matrix[ 0] = (cy*cz)                 * scx;
					matrix[ 1] = (sx*sy*cz + cx * sz)    * scx;
					matrix[ 2] = (-cx * sy*cz + sx * sz) * scx;
					matrix[ 3] = 0;
					matrix[ 4] = (-cy * sz)              * scy;
					matrix[ 5] = (-sx * sy*sz + cx * cz) * scy;
					matrix[ 6] = (cx*sy*sz + sx * cz)    * scy;
					matrix[ 7] = 0;
					matrix[ 8] = (sy)                    * scz;
					matrix[ 9] = (-sx * cy)              * scz;
					matrix[10] = (cx*cy)                 * scz;
					matrix[11] = 0;
					matrix[12] = Position.x;
					matrix[13] = Position.y;
					matrix[14] = Position.z;
					matrix[15] = 1;
				}

				// compute quaternion matrix

				void ComputeQuaternionMatrix()
				{
					float scx = Scaling.x;
					float scy = Scaling.y;
					float scz = Scaling.z;
				
					glm::mat4 R = glm::toMat4(Quaternion);

					//	M = T * R * S ;
					
					float *matrix = glm::value_ptr(M);

					float *r = glm::value_ptr(R);

					matrix[0] = r[0]  * scx;
					matrix[1] = r[1]  * scx;
					matrix[2] = r[2]  * scx;
					matrix[3] = 0;

					matrix[4] = r[4] * scy;
					matrix[5] = r[5] * scy;
					matrix[6] = r[6] * scy;
					matrix[7] = 0;
					
					matrix[ 8] = r[ 8] * scz;
					matrix[ 9] = r[ 9] * scz;
					matrix[10] = r[10] * scz;
					matrix[11] = 0;
					matrix[12] = Position.x;
					matrix[13] = Position.y;
					matrix[14] = Position.z;
					matrix[15] = 1;
					
					/*
					float wx, wy, wz, xx, yy, yz, xy, xz, zz, x2, y2, z2;

					// cache scaling factors

					float scx = Scaling.x;
					float scy = Scaling.y;
					float scz = Scaling.z;

					// get angles

					float Alpha = Rotation.x;
					float Phi   = Rotation.y;
					float Theta = Rotation.z;

					// clamp angles

					if (Alpha < 0.0) Alpha = fmod(Alpha, vml::math::PIMUL2) + vml::math::PIMUL2;
					else if (Alpha > vml::math::PI) Alpha = fmod(Alpha, vml::math::PIMUL2);

					if (Phi < 0.0) Phi = fmod(Phi, vml::math::PIMUL2) + vml::math::PIMUL2;
					else if (Phi > vml::math::PI) Phi = fmod(Phi, vml::math::PIMUL2);

					if (Theta < 0.0) Theta = fmod(Theta, vml::math::PIMUL2) + vml::math::PIMUL2;
					else if (Theta > vml::math::PI) Theta = fmod(Theta, vml::math::PIMUL2);

					glm::quat quat = glm::quat(glm::vec3(Alpha,Phi,Theta));

					// calculate coefficients

					x2 = quat.x + quat.x; 
					y2 = quat.y + quat.y;
					z2 = quat.z + quat.z;
					xx = quat.x * x2; 
					xy = quat.x * y2; 
					xz = quat.x * z2;
					yy = quat.y * y2; 
					yz = quat.y * z2; 
					zz = quat.z * z2;
					wx = quat.w * x2; 
					wy = quat.w * y2; 
					wz = quat.w * z2;

					float *matrix = glm::value_ptr(M);
					
					matrix[ 0] = (1.0f - (yy + zz)) *scx;
					matrix[ 1] = (xy + wz)			*scx;
					matrix[ 2] = (xz - wy)			*scx;
					matrix[ 3] = 0;
					
					matrix[ 4] = (xy - wz)			*scy;
					matrix[ 5] = (1.0f - (xx + zz)) *scy;
					matrix[ 6] = (yz + wx)			*scy;
					matrix[ 7] = 0;
					
					matrix[ 8] = (xz + wy)			*scz;
					matrix[ 9] = (yz - wx)			*scz;
					matrix[10] = (1.0f - (xx + yy)) *scz;
					matrix[11] = 0;
					
					matrix[12] = Position.x;
					matrix[13] = Position.y;
					matrix[14] = Position.z;
					matrix[15] = 1;
				*/
				}

				// Compute quaternion matrix

				void ComputePolarMatrix()												
				{

					// cache scaling factors

					float scx = Scaling.x;
					float scy = Scaling.y;
					float scz = Scaling.z;

					// get angles

					float Alpha = Rotation.x;
					float Phi   = Rotation.y;
					float Theta = Rotation.z;

					// clamp angles

					if (Alpha < 0.0) Alpha = fmod(Alpha, vml::math::PIMUL2) + vml::math::PIMUL2;
						else if (Alpha > vml::math::PI) Alpha = fmod(Alpha, vml::math::PIMUL2);

					if (Phi < 0.0) Phi = fmod(Phi, vml::math::PIMUL2) + vml::math::PIMUL2;
						else if (Phi > vml::math::PI) Phi = fmod(Phi, vml::math::PIMUL2);

					if (Theta < 0.0) Theta = fmod(Theta, vml::math::PIMUL2) + vml::math::PIMUL2;
						else if (Theta > vml::math::PI) Theta = fmod(Theta, vml::math::PIMUL2);

					// The following code is the non hardcoded 
					// matrix concatenated computation
					//
					// glm::vec3 up(0, 1, 0);
					//
					// glm::vec3 p(cx * cy, sx, cx * sy);
					//
					// glm::vec3 s(glm::normalize(glm::cross(p, up)));
					//
					// glm::vec3 u(glm::cross(s, p));
					//
					// glm::mat4 O(p.x, p.y, p.z, 0.0f,
					//			  u.x, u.y, u.z, 0.0f,
					//			  s.x, s.y, s.z, 0.0f,
					//			  0, 0, 0, 1.0f);
					//
					// glm::mat4 S( scx, 0.0f, 0.0f, 0.0f,
					//				0.0f,  scy, 0.0f, 0.0f,
					//				0.0f, 0.0f,  scz, 0.0f,
					//				0.0f, 0.0f, 0.0f, 1.0f);
					//
					// glm::mat4 T(1, 0, 0, 0,
					//	0, 1, 0, 0,
					//	0, 0, 1, 0,
					//	Position.x, Position.y, Position.z, 1);
					//
					// M = T * F * O * S;
					//
					// polar coordinates

					// The conversion map from matrices to quaternions has to be a homomorphism.
					// In words, the product of the quaternions equals the quaternion for the product of the matrices.

					float cx = cosf(Phi);
					float sx = sinf(Phi);
					float cy = cosf(Theta);
					float sy = sinf(Theta);
					
					
					glm::vec3 axis(cx * cy, sx, cx * sy);

					// create quaternion around this axis

					glm::quat Quaternion = glm::angleAxis(Alpha, axis);
					
					glm::mat4 Q = glm::toMat4(Quaternion);
					
					float *QMatrix = glm::value_ptr(Q);
					
					float f0 = QMatrix[0], f1 = QMatrix[1],  f2 = QMatrix[ 2];// , f3 = QMatrix[3];
					float f4 = QMatrix[4], f5 = QMatrix[5],  f6 = QMatrix[ 6]; //, f7 = QMatrix[7];
					float f8 = QMatrix[8], f9 = QMatrix[9], f10 = QMatrix[10];// , f11 = QMatrix[11];
					
					//
					/*
					glm::vec3 axis(cx * cy, sx, cx * sy);

					float sinAngle = sin(Alpha*0.5f);

					glm::quat Quaternion(cos(Alpha*0.5f), axis.x * sinAngle, axis.y * sinAngle, axis.z * sinAngle);

					float sqw = Quaternion.w*Quaternion.w;
					float sqx = Quaternion.x*Quaternion.x;
					float sqy = Quaternion.y*Quaternion.y;
					float sqz = Quaternion.z*Quaternion.z;
					
					float invs = 1.0f / (sqx + sqy + sqz + sqw);

					float f0  = ( sqx - sqy - sqz + sqw) * invs;
					float f5  = (-sqx + sqy - sqz + sqw) * invs;
					float f10 = (-sqx - sqy + sqz + sqw) * invs;

					float tmp1 = Quaternion.x*Quaternion.y;
					float tmp2 = Quaternion.z*Quaternion.w;

					float f1 = 2.0 * (tmp1 + tmp2) * invs;
					float f4 = 2.0 * (tmp1 - tmp2) * invs;

					tmp1 = Quaternion.x*Quaternion.z;
					tmp2 = Quaternion.y*Quaternion.w;

					float f2 = 2.0 * (tmp1 - tmp2) * invs;
					float f8 = 2.0 * (tmp1 + tmp2) * invs;

					tmp1 = Quaternion.y*Quaternion.z;
					tmp2 = Quaternion.x*Quaternion.w;

					float f6 = 2.0 * (tmp1 + tmp2) * invs;
					float f9 = 2.0 * (tmp1 - tmp2) * invs;
					*/
					// assumes axis is already normalised
					
					float r0 =  cx * cy , r1  = sx ,  r2 =  cx * sy;
					float r4 = -cy * sx , r5  = cx ,  r6 = -sx * sy;
					float r8 = -sy                 , r10 =  cy;
					
					// get parent matrix pointer

					float *matrix = glm::value_ptr(M);

					matrix[ 0] = (r0 * f0 + r1 * f4 + r2 *  f8) * scx;
					matrix[ 1] = (r0 * f1 + r1 * f5 + r2 *  f9) * scx;
					matrix[ 2] = (r0 * f2 + r1 * f6 + r2 * f10) * scx;
					matrix[ 3] =  0;
					//matrix[ 3] = r0 * f3 + r1 * f7 + r2 * f11;
					matrix[ 4] = (r4 * f0 + r5 * f4 + r6 *   f8) * scy;
					matrix[ 5] = (r4 * f1 + r5 * f5 + r6 *   f9) * scy;
					matrix[ 6] = (r4 * f2 + r5 * f6 + r6 *  f10) * scy;
					//matrix[ 7] = r4 * f3 + r5 * f7 + r6 * f11;
					matrix[ 7] = 0;
					matrix[ 8] = (r8 * f0 + r10 *  f8) * scz;
					matrix[ 9] = (r8 * f1 + r10 *  f9) * scz;
					matrix[10] = (r8 * f2 + r10 * f10) * scz;
					//matrix[11] = r8 * f3 + r10 * f11;
					matrix[11] = 0;
					matrix[12] = Position.x;
					matrix[13] = Position.y;
					matrix[14] = Position.z;
					matrix[15] = 1;
				}

				// transform model bounding box
				
				void TransformBoundingBoxes()
				{
					const float *m;
					glm::vec3 minx, miny, minz;
					glm::vec3 maxx, maxy, maxz;
					
					// compute oriented bounding box
					// the bounding box is computed transforming
					// models' mesh's bounding box by the model's
					// M matrix , which is the T * R * S matrix

					// cache model's M matrix

					m = glm::value_ptr(M);

					// get's model's mesh bounding box coordinates

					const glm::vec3 &Bmin = GetCurrentMesh()->GetBoundingBoxMin();
					const glm::vec3 &Bmax = GetCurrentMesh()->GetBoundingBoxMax();
					
					// cache transfomred vertices

					minx.x = Bmin.x*m[0]; minx.y = Bmin.x*m[1]; minx.z = Bmin.x*m[ 2];
					miny.x = Bmin.y*m[4]; miny.y = Bmin.y*m[5]; miny.z = Bmin.y*m[ 6];
					minz.x = Bmin.z*m[8]; minz.y = Bmin.z*m[9]; minz.z = Bmin.z*m[10];
					
					maxx.x = Bmax.x*m[0]; maxx.y = Bmax.x*m[1]; maxx.z = Bmax.x*m[ 2];
					maxy.x = Bmax.y*m[4]; maxy.y = Bmax.y*m[5]; maxy.z = Bmax.y*m[ 6];
					maxz.x = Bmax.z*m[8]; maxz.y = Bmax.z*m[9]; maxz.z = Bmax.z*m[10];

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
				// ---------------------------------------------------------------
				// ---------------------------------------------------------------
				// ---------------------------------------------------------------
				// Metrics get / set  functions
				
				const glm::vec3 &GetBoundingBoxCenter() const 
				{
					return BoundingBoxCenter; 
				}
				
				const glm::vec3 &GetBoundingBoxHalfExtents() const 
				{
					return BoundingBoxHalfExtents; 
				}
				
				const glm::vec3 &GetBoundingBoxExtents() const 
				{
					return BoundingBoxExtents; 
				}
		
				const glm::vec3 *GetOrientedBoundingBox() const 
				{
					return OrientedBoundingBox; 
				}
			
				const glm::vec3 *GetAlignedBoundingBox() const 
				{
					return AlignedBoundingBox; 
				}
			
				const glm::vec3 &GetOrientedBoundingBoxMetrics() const
				{
					return OrientedBoundingBoxMetrics;
				}

				float GetRadius() const 
				{
					return Radius; 
				}
				
				float GetDiameter() const 
				{
					return Radius * 2.0f; 
				}

				size_t GetTexturesCount() const
				{
					return TexturesCount;
				}

				// ---------------------------------------------------------------
				// ---------------------------------------------------------------
				// ---------------------------------------------------------------
				// ---------------------------------------------------------------
				// Get model flags internal

				bool IsInvisible() const 
				{
					return vml::bits32::Get(Flags, INVISIBLE); 
				}
				
				bool IsHovered() const 
				{
					return vml::bits32::Get(Flags, HOVERED); 
				}
				
				bool IsSelected() const 
				{
					return vml::bits32::Get(Flags, SELECTED); 
				}
				
				bool IsRenderModeWire() const 
				{
					return vml::bits32::Get(Flags, RENDER_WIRE);
				}
				
				bool IsRenderModeSolid() const 
				{
					return vml::bits32::Get(Flags, RENDER_SOLID);
				}
				
				bool IsAABoundingBoxVisible()	const 
				{
					return vml::bits32::Get(Flags, DRAW_AABBOX); 
				}

				bool IsAOBoundingBoxVisible()	const
				{
					return vml::bits32::Get(Flags, DRAW_AOBBOX);
				}

				// ---------------------------------------------------------------
				// ---------------------------------------------------------------
				// ---------------------------------------------------------------
				// ---------------------------------------------------------------
				// Get model's matrices references

				const glm::mat4 &GetM() const 
				{ 
					return M; 
				}
				
				const glm::mat4 &GetMV() const 
				{ 
					return MV; 
				}
				
				const glm::mat3 &GetNV() const
				{ 
					return NV; 
				}
				
				const glm::mat4 &GetMVP() const 
				{ 
					return MVP; 
				}
				
				float *GetMptr() 	 
				{ 
					return glm::value_ptr(M); 
				}
				
				float *GetNVptr()		  
				{ 
					return glm::value_ptr(NV); 
				}
				
				float *GetMVptr()		  
				{ 
					return glm::value_ptr(MV); 
				}
				
				float *GetMVPptr()	  
				{ 
					return glm::value_ptr(MVP); 
				}

				const glm::vec3 &GetForwardVector() const
				{
					return Forward;
				}

				const glm::vec3 &GetRightVector() const
				{
					return Right;
				}

				const glm::vec3 &GetUpVector() const
				{
					return Up;
				}

				glm::vec3 GetTransformedPosition() const
				{
					const float *m = glm::value_ptr(M);

					return glm::vec3(m[12], m[13], m[14]);
				}

				// ---------------------------------------------------------------
				// ---------------------------------------------------------------
				// ---------------------------------------------------------------
				// ---------------------------------------------------------------
				// Set bouding box drawing mode 

				void SetAABoundingBoxToTrue()  
				{
					vml::bits32::SetToTrue(Flags, DRAW_AABBOX); 
				}
				
				void SetAABoundingBoxToFalse()
				{
					vml::bits32::SetToFalse(Flags, DRAW_AABBOX); 
				}

				void SetAOBoundingBoxToTrue()
				{
					vml::bits32::SetToTrue(Flags, DRAW_AOBBOX);
				}

				void SetAOBoundingBoxToFalse()
				{
					vml::bits32::SetToFalse(Flags, DRAW_AOBBOX);
				}

				void SetRefSystemToTrue()
				{
					vml::bits32::SetToTrue(Flags, DRAW_REFSYSTEM);
				}

				void SetRefSystemToFalse()
				{
					vml::bits32::SetToFalse(Flags, DRAW_REFSYSTEM);
				}

				// -----------------------------------------------------------------
				// bounding sphere functions 

				void SetBoundingSphereToTrue()
				{
					vml::bits32::SetToTrue(Flags, DRAW_BSPHERE);
				}

				void SetBoundingSphereToFalse()
				{
					vml::bits32::SetToFalse(Flags, DRAW_BSPHERE);
				}

				bool IsBoundingSphereVisible() 
				{
					return vml::bits32::Get(Flags, DRAW_BSPHERE);
				}
			
				bool IsRefSystemVisible()
				{
					return vml::bits32::Get(Flags, DRAW_REFSYSTEM);
				}

				// ---------------------------------------------------------------
				// ---------------------------------------------------------------
				// ---------------------------------------------------------------
				// ---------------------------------------------------------------
				// Transformations

				// Resets transformations

				void ResetTransformations()														
				{
					Position = OldPosition;
					Rotation = OldRotation;
					Scaling = OldScaling;
				}

				// ---------------------------------------------------------------
				// ---------------------------------------------------------------
				// ---------------------------------------------------------------
				// ---------------------------------------------------------------
				// Sets models' flag for selected state
		
				void SetSelectedToTrue()
				{
					vml::bits32::SetToTrue(Flags, SELECTED); 
				}
				
				void SetSelectedToFalse()  
				{
					vml::bits32::SetToFalse(Flags, SELECTED); 
				}
				
				void SetInvisibleToTrue()  
				{
					vml::bits32::SetToTrue(Flags, INVISIBLE); 
				}
				
				void SetInvisibleToFalse() 
				{
					vml::bits32::SetToFalse(Flags, INVISIBLE); 
				}

				// sets models' flag for hovered state

				void SetHoveredToTrue()
				{
					vml::bits32::SetToTrue(Flags, HOVERED);
				}

				void SetHoveredToFalse()
				{
					vml::bits32::SetToFalse(Flags, HOVERED);
				}

				// sets flag for debug redner state
				// this is a toggle bit, if RENDER_WIRE bit is set to true
				// model will be rendered in wire mode , else it will be
				// rendered in solid mode

				void SetDebugRenderWire()
				{
					vml::bits32::SetToTrue(Flags, RENDER_WIRE);
					vml::bits32::SetToFalse(Flags, RENDER_SOLID);
				}

				void SetDebugRenderSolid()
				{
					vml::bits32::SetToFalse(Flags, RENDER_WIRE);
					vml::bits32::SetToTrue(Flags, RENDER_SOLID);
				}

				int GetDebugRenderMode() const
				{
					if (vml::bits32::Get(Flags, RENDER_SOLID)) return RENDER_SOLID;
					return RENDER_WIRE;
				}

				// ---------------------------------------------------------------
				// ---------------------------------------------------------------
				// ---------------------------------------------------------------
				// ---------------------------------------------------------------
				// Set / get culling flags

				// set culling flags

				void Model3d::SetCullingFlags(int mode)
				{
					switch (mode)
					{
						case 0:
								vml::bits32::SetToTrue(Flags , FRUSTUM_OUT);
								vml::bits32::SetToFalse(Flags, FRUSTUM_IN);
								vml::bits32::SetToFalse(Flags, FRUSTUM_INTERSECTED);
						break;

						case 1:
								vml::bits32::SetToTrue(Flags , FRUSTUM_IN);
								vml::bits32::SetToFalse(Flags, FRUSTUM_OUT);
								vml::bits32::SetToFalse(Flags, FRUSTUM_INTERSECTED);
						break;

						case 2:
								vml::bits32::SetToTrue(Flags , FRUSTUM_INTERSECTED);
								vml::bits32::SetToFalse(Flags, FRUSTUM_OUT);
								vml::bits32::SetToFalse(Flags, FRUSTUM_IN);
						break;

						default:
								vml::os::Error("Allowed culling flags for object are 0,1,2");
						break;

					}
				}

				// get frustum flags

				int GetCullingFlags() const
				{
					if (vml::bits32::Get(Flags, FRUSTUM_OUT))		  return FRUSTUM_OUT;
					if (vml::bits32::Get(Flags, FRUSTUM_IN))		  return FRUSTUM_IN;
					if (vml::bits32::Get(Flags, FRUSTUM_INTERSECTED)) return FRUSTUM_INTERSECTED;

					// we never get here 

					return -1;
				}

				bool IsModelInFrusutm()
				{
					return vml::bits32::Get(Flags, FRUSTUM_IN);
				}

				bool IsModelOutOfFrustum()
				{
					return vml::bits32::Get(Flags, FRUSTUM_OUT);
				}

				bool IsModelIntersectedByFrustum()
				{
					return vml::bits32::Get(Flags, FRUSTUM_INTERSECTED);
				}

				// ---------------------------------------------------------------
				// ---------------------------------------------------------------
				// ---------------------------------------------------------------
				// ---------------------------------------------------------------
				// Shaders

				const vml::shaders::GlShaderProgram *Model3d::GetShader() const
				{
					return Shader;
				}

				// add a shader 

				void AddShader(const unsigned int shader)
				{
					switch (shader)
					{
						case vml::shaders::GlShaderProgram::DIRECTIONAL_LIGHT    : Shader = vml::ShaderStore->Load("debug\\debug_phong_dir.shd");		break;
						case vml::shaders::GlShaderProgram::POINT_LIGHT          : Shader = vml::ShaderStore->Load("debug\\debug_phong_point.shd");	break;
						case vml::shaders::GlShaderProgram::PBR_POINT_LIGHT      : Shader = vml::ShaderStore->Load("pbr\\pbr_point_light.shd");		break;
						case vml::shaders::GlShaderProgram::TEXTURED_NO_LIGHT	 : Shader = vml::ShaderStore->Load("debug\\debug_texture.shd");		break;
						default:
							vml::os::Error("Model3d : Unknown shader type");
						break;
					}
				}

				// add texture
			
				void AddTexture(const std::string &textname)
				{
					if ( TexturesCount>=MAX_TEXURES_NUM)
						vml::os::Error("Model3d : Maximum number of textures exceeeded");
					Textures[TexturesCount++] = vml::TextureStore->Load(textname);
				}

				// ---------------------------------------------------------------
				
				vml::meshes::Mesh3d* AddMultipleMesh(const std::string &filename)
				{
					// check if mesh is already present
					vml::meshes::Mesh3d* newMesh = vml::MeshStore->Load(filename, nullptr);
					Meshes.emplace_back(newMesh);
					return newMesh;
				}

				void GetNextMesh()
				{
					CurrentMesh++;
					int size = (int)Meshes.size() - 1;
					if (CurrentMesh > size)
							CurrentMesh = size;
				}

				void GetPrevMesh()
				{
					CurrentMesh--;
					if (CurrentMesh <= 0) CurrentMesh = 0;
				}

				int GetCurrentMeshFrame() const
				{
					return CurrentMesh;
				}

				void SetMesh(int pos)
				{
					CurrentMesh = pos;
					if (CurrentMesh <= 0) CurrentMesh = 0;
					if (CurrentMesh > Meshes.size() - 1)
						CurrentMesh = Meshes.size() - 1;
				}

				// ---------------------------------------------------------------
				// ---------------------------------------------------------------
				// ---------------------------------------------------------------
				// ---------------------------------------------------------------
				// ctor / dtor
	
				Model3d( const std::string &screenname,
						 const std::string &filename,
						 unsigned int flags,
						 unsigned int shader,
						 glm::vec3 pos=glm::vec3(0,0,0),
						 glm::vec3 angles=glm::vec3(0,0,0),
						 glm::vec3 scaling=glm::vec3(1,1,1))
				 {
					 	 				
					if ( screenname.empty() ) 
						 vml::os::Error("Null screen name is not allowed");

					ScreenName=vml::strings::StringUtils::TrimAndLower( screenname );

	 				if ( filename.empty() ) 
						vml::os::Error("Null mesh resource filename is not allowed for model ' %s '",ScreenName.c_str() );

					// uploads the requested mesh

					Meshes.emplace_back( vml::MeshStore->Load(filename,nullptr) );
					
					CurrentMesh = 0;

					// set model data

					Position =pos;
					Rotation =vml::math::DEGTORAD * angles;
					Scaling	 =scaling;

					if ( Scaling.x==0.0f || Scaling.y==0.0f || Scaling.z==0.0f )
						vml::os::Error("Scale cannot be null for model ' %s '", ScreenName.c_str());
										
					OldPosition		= Position;
					OldRotation		= Rotation;
					OldScaling		= Scaling;
					Radius			= 0.0f;
					M				= glm::mat4(1.0f);
					MV				= glm::mat4(1.0f);
					MVP				= glm::mat4(1.0f);
					NV				= glm::mat3(1.0f);
					Right			= glm::vec3(1,0,0);
					Up				= glm::vec3(0,1,0);
					Forward			= glm::vec3(0,0,1);
					LockPos			= glm::bvec3(1, 1, 1);
					LockAngle		= glm::bvec3(0, 0, 0);
					LockScale		= glm::bvec3(0, 0, 0);
					OldDir			= glm::vec3(0, 0, 0);
					Dir				= glm::vec3(0, 0, 0);
					Parent			= nullptr;
					Shader			= nullptr;
					Flags			= flags;
					ObjectType		= "Model";
					NestingLevel	= 0;
					TexturesCount	= 0;

					// initialise bounding box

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

					// initialize texture pointers

					for (size_t i = 0; i < MAX_TEXURES_NUM; ++i) 
						Textures[i] = nullptr; 

					// if render states are not set, provide a debug renderer
					// with at leas a wireframe model rendered
					
					bool wire = vml::bits32::Get(Flags, RENDER_WIRE);
					bool solid = vml::bits32::Get(Flags, RENDER_SOLID);

					if ( wire && !solid ) 
					{
						vml::bits32::SetToTrue(Flags, RENDER_WIRE);
						vml::bits32::SetToFalse(Flags, RENDER_SOLID);
					}

					if ( !wire && solid )
					{
						vml::bits32::SetToFalse(Flags, RENDER_WIRE);
						vml::bits32::SetToTrue(Flags, RENDER_SOLID);
					}

					if ( (!wire && !solid) || ( wire && solid) )
					{
						vml::bits32::SetToTrue(Flags, RENDER_WIRE);
						vml::bits32::SetToFalse(Flags, RENDER_SOLID);
					}

					// if rotation flags are not set, provide a way
					// to use euler rotation computation for matrix computations

					bool euler       = vml::bits32::Get(Flags, EULER);
					bool quaternions = vml::bits32::Get(Flags, QUATERNIONS);
					bool polar       = vml::bits32::Get(Flags, POLAR);

					// if angles flag is not euler, quaternion or polar, 
					// then default to euler

					if ( !( ( euler && !quaternions && !polar) || 
						    (!euler &&  quaternions && !polar) || 
						    (!euler && !quaternions &&  polar) ) )
					{
						vml::bits32::SetToTrue(Flags , EULER);
						vml::bits32::SetToFalse(Flags, QUATERNIONS);
						vml::bits32::SetToFalse(Flags, POLAR);
					}

					// computes scaled bounding sphere and scaled bounding box
				
					ComputeBoundingBox(Meshes[CurrentMesh]);
			
					// add a default shader

					AddShader(shader);
				}
				  		
				// destructor

				~Model3d()
				{
					ReleaseAll();

					Log.Out("Model3d instance", "Releasing instance of Model3d", ScreenName.c_str());
				}
				
			}; 
	}
} 

