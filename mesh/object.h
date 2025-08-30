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
//	The above copyright notice and this permission notice shall be included in-
//	all copies or substantial portions of the Software.
//
//	THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
//	IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
//	FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
//	AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
//	LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
//	OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
//	THE SOFTWARE.

///////////////////////////////////////////////////////////////////////////
// To DO: 


namespace vml
{
	namespace objects
	{
		///////////////////////////////////////////////////////////////////////////
		//	class Object Frustum

		class ObjectFrustm
		{
			private:

				vml::models::Model3d *AttachedModel;
				glm::vec3 Up;
				glm::vec3 Right;
				glm::vec3 Fwd;
				glm::vec3 Pos;

			public:

				glm::vec3 A0, B0, C0, D0;
				glm::vec3 A1, B1, C1, D1;
				float ZMin,ZMax;
				float Deg0,Deg1;
				glm::vec4 Planes[6];			// frustum planes

				// -----------------------------------------------------------------
				// build a frustum , it is alwasy computed around the 
				// current rootmodel

				void ComputeFrustum()
				{
					
					float W, H;
					float cx0, sx0;
					float cx1, sx1;
					glm::vec3 zminpos;
					glm::vec3 zmaxpos;
					glm::vec3 fwdW;
					glm::vec3 upH;
					glm::vec3 U, V;
					float tg0, tg1;
					float d;

					// frusutm vector are oriented towards model's 'head'

					Up    =  AttachedModel->GetUpVector();
					Right = -AttachedModel->GetRightVector();
					Fwd   =  AttachedModel->GetForwardVector();
					Pos = AttachedModel->GetTransformedPosition();

					// compute angles
					
					sx0 = sin(Deg0);
					cx0 = cos(Deg0);
					
					sx1 = sin(Deg1);
					cx1 = cos(Deg1);

					if (cx0 > -vml::math::EPSILON && cx0 < vml::math::EPSILON)
						cx0 = vml::math::EPSILON;
					if (cx1 > -vml::math::EPSILON && cx1 < vml::math::EPSILON)
						cx1 = vml::math::EPSILON;

					tg0 = sx0 / cx0;
					tg1 = sx1 / cx1;

					// near plane

					zminpos = Pos + ZMin * Right;

					W = ZMin * tg0;
					H = ZMin * tg1;

					fwdW = Fwd * W;
					upH  = Up * H;

					A1 = zminpos + fwdW + upH;
					B1 = zminpos - fwdW + upH;
					C1 = zminpos - fwdW - upH;
					D1 = zminpos + fwdW - upH;

					// far plane

					zmaxpos = Pos + ZMax * Right;

					W = ZMax * tg0;
					H = ZMax * tg1;

					fwdW = Fwd * W;
					upH  = Up * H;

					A0 = zmaxpos + fwdW + upH;
					B0 = zmaxpos - fwdW + upH;
					C0 = zmaxpos - fwdW - upH;
					D0 = zmaxpos + fwdW - upH;

					// left plane
		
					U = A1 - A0;
					V = D1 - A0;
					Planes[0].x = U[1] * V[2] - U[2] * V[1];
					Planes[0].y = U[2] * V[0] - U[0] * V[2];
					Planes[0].z = U[0] * V[1] - U[1] * V[0];
					d = sqrtf(Planes[0].x*Planes[0].x + Planes[0].y*Planes[0].y + Planes[0].z*Planes[0].z);
					if (d > -vml::math::EPSILON && d < vml::math::EPSILON) d = vml::math::EPSILON;
					d = 1.0f / d;
					Planes[0].x *= d;
					Planes[0].y *= d;
					Planes[0].z *= d;
					Planes[0].w = -A0.x*Planes[0].x - A0.y*Planes[0].y - A0.z*Planes[0].z;

					// top plane

					U = B1 - B0;
					V = A1 - B0;
					Planes[1].x = U[1] * V[2] - U[2] * V[1];
					Planes[1].y = U[2] * V[0] - U[0] * V[2];
					Planes[1].z = U[0] * V[1] - U[1] * V[0];
					d = sqrtf(Planes[1].x*Planes[1].x + Planes[1].y*Planes[1].y + Planes[1].z*Planes[1].z);
					if (d > -vml::math::EPSILON && d < vml::math::EPSILON) d = vml::math::EPSILON;
					d = 1.0f / d;
					Planes[1].x *= d;
					Planes[1].y *= d;
					Planes[1].z *= d;
					Planes[1].w = -B0.x*Planes[1].x - B0.y*Planes[1].y - B0.z*Planes[1].z;

					// right plane

					U = C1 - C0;
					V = B1 - C0;
					Planes[2].x = U[1] * V[2] - U[2] * V[1];
					Planes[2].y = U[2] * V[0] - U[0] * V[2];
					Planes[2].z = U[0] * V[1] - U[1] * V[0];
					d = sqrtf(Planes[2].x*Planes[2].x + Planes[2].y*Planes[2].y + Planes[2].z*Planes[2].z);
					if (d > -vml::math::EPSILON && d < vml::math::EPSILON) d = vml::math::EPSILON;
					d = 1.0f / d;
					Planes[2].x *= d;
					Planes[2].y *= d;
					Planes[2].z *= d;
					Planes[2].w = -C0.x*Planes[2].x - C0.y*Planes[2].y - C0.z*Planes[2].z;
					
					// bottom plane

					U = D1 - D0;
					V = C1 - D0;
					Planes[3].x = U[1] * V[2] - U[2] * V[1];
					Planes[3].y = U[2] * V[0] - U[0] * V[2];
					Planes[3].z = U[0] * V[1] - U[1] * V[0];
					d = sqrtf(Planes[3].x*Planes[3].x + Planes[3].y*Planes[3].y + Planes[3].z*Planes[3].z);
					if (d > -vml::math::EPSILON && d < vml::math::EPSILON) d = vml::math::EPSILON;
					d = 1.0f / d;
					Planes[3].x *= d;
					Planes[3].y *= d;
					Planes[3].z *= d;
					Planes[3].w = -D0.x*Planes[3].x - D0.y*Planes[3].y - D0.z*Planes[3].z;
					
					// near plane

					U = B0 - A0;
					V = A0 - C0;
					Planes[4].x = U[1] * V[2] - U[2] * V[1];
					Planes[4].y = U[2] * V[0] - U[0] * V[2];
					Planes[4].z = U[0] * V[1] - U[1] * V[0];
					d = sqrtf(Planes[4].x*Planes[4].x + Planes[4].y*Planes[4].y + Planes[4].z*Planes[4].z);
					if (d > -vml::math::EPSILON && d < vml::math::EPSILON) d = vml::math::EPSILON;
					d = 1.0f / d;
					Planes[4].x *= d;
					Planes[4].y *= d;
					Planes[4].z *= d;
					Planes[4].w = -A0.x*Planes[4].x - A0.y*Planes[4].y - A0.z*Planes[4].z;

					// far plane

					U = B1 - A1;
					V = C1 - A1;
					Planes[5].x = U[1] * V[2] - U[2] * V[1];
					Planes[5].y = U[2] * V[0] - U[0] * V[2];
					Planes[5].z = U[0] * V[1] - U[1] * V[0];
					d = sqrtf(Planes[5].x*Planes[5].x + Planes[5].y*Planes[5].y + Planes[5].z*Planes[5].z);
					if (d > -vml::math::EPSILON && d < vml::math::EPSILON) d = vml::math::EPSILON;
					d = 1.0f / d;
					Planes[5].x *= d;
					Planes[5].y *= d;
					Planes[5].z *= d;
					Planes[5].w = -A1.x*Planes[5].x - A1.y*Planes[5].y - A1.z*Planes[5].z;

				}

				// -----------------------------------------------------------------
				// test a model's sphere against frustum

				int TestSphere(const glm::vec3 &position, const float r)
				{
					float centerx = position.x;
					float centery = position.y;
					float centerz = position.z;
					float d;
					
					int result = 1;
					
					d = Planes[0].x*centerx + Planes[0].y*centery + Planes[0].z*centerz + Planes[0].w;

					if (d + r < 0.0f) return 0;
					if (d - r < 0.0f) result = 2;
					
					d = Planes[1].x*centerx + Planes[1].y*centery + Planes[1].z*centerz + Planes[1].w;

					if (d + r < 0.0f) return 0;
					if (d - r < 0.0f) result = 2;
					
					d = Planes[2].x*centerx + Planes[2].y*centery + Planes[2].z*centerz + Planes[2].w;
					
					if (d + r < 0.0f) return 0;
					if (d - r < 0.0f) result = 2;
					
					d = Planes[3].x*centerx + Planes[3].y*centery + Planes[3].z*centerz + Planes[3].w;
					
					if (d + r < 0.0f) return 0;
					if (d - r < 0.0f) result = 2;
					
					d = Planes[4].x*centerx + Planes[4].y*centery + Planes[4].z*centerz + Planes[4].w;

					if (d + r < 0.0f) return 0;
					if (d - r < 0.0f) result = 2;

					d = Planes[5].x*centerx + Planes[5].y*centery + Planes[5].z*centerz + Planes[5].w;

					if (d + r < 0.0f) return 0;
					if (d - r < 0.0f) result = 2;
					
					return result;
				}

				//------------------------------------------------------------------

				void AttachToModel(vml::models::Model3d *model)
				{
					if (!model)
						vml::os::Error("Cannot attach object frustum to null model ");

					AttachedModel = model;
				}

				//------------------------------------------------------------------
				// ctor / dtor

				 ObjectFrustm()
				 {
					 ZMin		   = 15.0f;
					 ZMax		   = 130.0f;
					 Deg0		   = 10.0f*vml::math::DEGTORAD;
					 Deg1		   = 10.0f*vml::math::DEGTORAD;
					 
					 AttachedModel = nullptr;
				 }

				 ~ObjectFrustm()
				 {}

		};

		///////////////////////////////////////////////////////////////////////////
		//	class CObjectCore;

		class Object3d
		{
			
			private:
				
				//------------------------------------------------------------------
				// private data
				
				std::string					FileName;					// filename for this object includes full path
				std::string					ScreenName;					// screenname for this object
				vml::models::Model3d**		Stack;						// stacked breadth-first hierarchyical transformation
				glm::vec3					BoundingBoxCenter;			// center computed from oriented bounding box
				glm::vec3					BoundingBoxHalfExtents;		// center computed from oriented bounding box
				glm::vec3					BoundingBoxExtents;			// bounding box extents
				glm::vec3					AlignedBoundingBox[8];		// aligned bounding box vertices
				glm::vec3					OrientedBoundingBox[8];		// aligned bounding box vertices
				float						Radius;						// radius for this object
				int							CurrentModel;				// current model
				unsigned int				Flags;						// bitflag used for flagging
				glm::vec3					Scaling;					// scale factor
				glm::vec3					OldScaling;					// scale factor
				glm::vec3					Forward;					// Forward vector
				glm::vec3					Right;						// Right vector
				glm::vec3					Up;							// Up vector
				std::string					ObjectType;					// Object type string
				unsigned int				Id;							// Object Id
				static unsigned int			ObjectInstanceCounter;		// Object Instance Counter
				float						Mass;						// Newtonian Mass
				float						RestitutionFactor;			// Restitution factor
				std::vector<vml::geo3d::collisions::EllipsoidCollider*> EllipsoidColliders;

				//------------------------------------------------------------------
				// finalized state flag (internal )

				static const unsigned int	FINALIZED = vml::bits32::BIT16;

				//------------------------------------------------------------------
				// copy constructor is private
				// no copies allowed since classes
				// are referenced
		
				Object3d ( Object3d &Object )
				{
				}

				//------------------------------------------------------------------
				// overload operator is private, 
				// no copies allowed since classes
				// are referenced

				Object3d &operator = ( Object3d &Object )
				{
					if ( this==&Object )	return *this;
					return *this;
				}

				//------------------------------------------------------------------
				// release all items
				
				void ReleaseAll()
				{
					// meshes are released through the resource manager

					 for ( size_t i=0; i<Models.size(); ++i )
						 delete ( Models[i] );

					// delete models array

					 Models.clear();

					 // delete colliders

					 for (size_t i = 0; i < EllipsoidColliders.size(); ++i)
						 delete EllipsoidColliders[i];

					 // delete colliders array

					 EllipsoidColliders.clear();

					// delete stack

					if ( Stack )  
					{
						delete Stack; 
						Stack=nullptr;
					}

				}
		
				// -------------------------------------------------------------
				// compute stack base on hierarchy between object's models
				
				void ComputeStack()
				{
					
					// allocate space for stack, the stack is used for 
					// hierarchical matrix transformation
			
					if ( Stack )  { delete Stack; Stack=nullptr; }

					Stack= new vml::models::Model3d *[ Models.size() ];

					// initial stack counter position

					size_t sc=1;

					// root model is always at 0 position

					Stack[0]=Models[0];

					for ( size_t sp=0; sp<sc; ++sp )
					{
						for ( size_t j=0; j<Stack[sp]->GetChildCount(); ++j )
						{
							Stack[sc++]=Stack[sp]->GetChild(j);
						}
					}
					
					Log.Out("Object", "Connected", ScreenName, vml::strings::StringFormat::Text("Connected {0} models", sc));

					if ( sc!=Models.size() )
						vml::os::Error("Object Instance %s  : All models must be connected", ScreenName.c_str());
				
					// create full path string for each model
				
					Stack[0]->FullPathScreenName = "root\\"+Stack[0]->GetScreenName();
			
					for ( size_t i=1; i<Models.size();++i)
						Stack[i]->FullPathScreenName = Stack[i]->GetParent()->FullPathScreenName + "\\" + vml::strings::SplitPath::GetTitle(Stack[i]->GetScreenName());

				}
				
				//-------------------------------------------------------------
				// recursive print tree

				void DumpTreeRecursive(std::string &text, vml::models::Model3d *node, int level)
				{
					
					int flags = node->GetFlags();
				
					std::string spaces;
					for (size_t i = 0; i<level; i++) spaces += "\t";
					
					const std::string &name = vml::strings::SplitPath::GetName(node->GetScreenName());
					
					const std::string &filename = node->GetCurrentMesh()->GetResourceFileName();
					const glm::vec3 &pos = node->GetPosition();
					const glm::vec3 &rot = node->GetAngles()*vml::math::RADTODEG;
					const glm::vec3 &scale = node->GetScaling();
					const glm::vec3 &lockpos = node->GetLockPosition();
					const glm::vec3 &lockrot = node->GetLockAngles();
					const glm::vec3 &lockscale = node->GetLockScaling();

					text += spaces + name + "\n" + spaces + "{\n\n";
				
					// remove meshes path from resource filename

					std::string meshname =vml::strings::StringUtils::RemoveSubstring(filename, vml::Paths.GetDir("meshes\\"));

					text += spaces + "\tMesh=\"" + meshname + "\";\n";
					
					if (vml::bits32::Get(flags, vml::models::Model3d::RENDER_WIRE))
						text += spaces + "\tRenderMode = \"Wire\";\n";
					if (vml::bits32::Get(flags, vml::models::Model3d::RENDER_SOLID))
						text += spaces + "\tRenderMode = \"Solid\";\n";

					if (vml::bits32::Get(flags, vml::models::Model3d::INVISIBLE))
						text += spaces+"\tInvisible = \"True\";\n";
					else
						text += spaces +"\tInvisible = \"False\";\n";
					
					if (vml::bits32::Get(flags, vml::models::Model3d::EULER))
						text += spaces + "\tAngles = \"Euler\";\n";
					
					if (vml::bits32::Get(flags, vml::models::Model3d::QUATERNIONS))
						text += spaces + "\tAngles = \"Quaternions\";\n";
					
					text += spaces + "\tShader = \""+ node->GetShader()->GetTypeString() + "\";\n";
					text += spaces + "\tPos= " + vml::strings::StringFormat::Text("{0} ,{1}, {2}", pos.x, pos.y, pos.z) + " ;\n";
					text += spaces + "\tRot= " + vml::strings::StringFormat::Text("{0} ,{1}, {2}", rot.x, rot.y, rot.z) + " ;\n";
					text += spaces + "\tScale= " + vml::strings::StringFormat::Text("{0} ,{1}, {2}", scale.x, scale.y, scale.z) + " ;\n";

					text += "\n";
					
					for (size_t i = 0; i<node->Child.size(); ++i)
						DumpTreeRecursive(text, node->Child[i], level + 1);
					
					text += spaces + "}\n\n";
				
				}

		public :
						
				vml::math::Force			ForceRb;					// resistive viscous force
				vml::math::Force			Force;						// Newtonian force
				glm::vec3					Velocity;					// velocity
				glm::vec3					Accelleration;				// accelleration
				vml::objects::ObjectFrustm  Frustum;

				//-------------------------------------------------------------------------
				// status flags

				// render status for debug rendering

				static const unsigned int	RENDER_WIRE				= vml::bits32::BIT0;
				static const unsigned int	RENDER_SOLID			= vml::bits32::BIT1;

				// render states

				static const unsigned int	DRAW_AABBOX				= vml::bits32::BIT2;
				static const unsigned int	DRAW_AOBBOX				= vml::bits32::BIT3;
				static const unsigned int   DRAW_BSPHERE			= vml::bits32::BIT4;

				// frustum culling flags ( internal )

				static const unsigned int	FRUSTUM_OUT				= vml::bits32::BIT6;
				static const unsigned int	FRUSTUM_IN				= vml::bits32::BIT7;
				static const unsigned int	FRUSTUM_INTERSECTED		= vml::bits32::BIT8;
	
				// editing flags used for debugging / editor(s) ( internal )

				static const unsigned int	HOVERED					= vml::bits32::BIT10;
				static const unsigned int	SELECTED				= vml::bits32::BIT11;

				// specify rotation transformation

				static const unsigned int	QUATERNIONS				= vml::bits32::BIT12;
				static const unsigned int	EULER					= vml::bits32::BIT13;
				static const unsigned int	AXISANGLE			    = vml::bits32::BIT5;

				// deliever flags to children

				static const unsigned int   CHILDRENTOO				= vml::bits32::BIT14;
				static const unsigned int   HASFRUSTUM				= vml::bits32::BIT15;

				//-------------------------------------------------------------------------
				// data structs

				std::vector<vml::models::Model3d*>	Models;			// models building up the object

				//-------------------------------------------------------------------------
				// adds a model to the current object
		
				vml::models::Model3d *AddModel( const std::string &modelscreenname,
												const std::string &filename,
												const glm::vec3 &pos,
												const glm::vec3 &rot,
												const glm::vec3 &scale,
												const unsigned int flags,
												const unsigned int shader )
				{
					//create resource screenname string as :  Object/Model
					
					std::string ModelScreenName=ScreenName+"\\"+vml::strings::StringUtils::TrimAndLower(modelscreenname);
							
					for ( size_t i=0; i<Models.size(); ++i )
					{
					  if ( ModelScreenName==Models[i]->GetScreenName() )
					  {
						   vml::os::Error("Object Instance %s  : Screen name must be unique",ScreenName.c_str());
					  }
					}
					
					Log.Out("Object",ScreenName.c_str(),vml::strings::StringFormat::Text("Adding new model to object '{0}'",filename.c_str()).c_str() );

					// create a new model

					vml::models::Model3d *NewModel= new vml::models::Model3d( ModelScreenName,filename, flags,shader,pos,rot,scale );

					// store this model into object's model array

					Models.emplace_back ( NewModel );

					return NewModel;
					
				}

				// -------------------------------------------------------------
				// add collider to model

				vml::geo3d::collisions::EllipsoidCollider *AddEllipsoidCollider(vml::models::Model3d *model,const glm::vec3 &relpos, const glm::vec3 &radii)
				{
					vml::geo3d::collisions::EllipsoidCollider* ec = new vml::geo3d::collisions::EllipsoidCollider(model,relpos,radii);
					EllipsoidColliders.emplace_back(ec);
					return ec;
				}

				vml::geo3d::collisions::EllipsoidCollider* GetEllipsoidCollider(int i)
				{
					if ( i<0 || i>EllipsoidColliders.size()-1)
						vml::os::Error("Object3d Instance %s  : Colliders out of range", ScreenName.c_str());

					return EllipsoidColliders[i];
				}

				int GetEllipsoidCollidersCount() const
				{
					return EllipsoidColliders.size();
				}

				// -------------------------------------------------------------
				// link parts togheter
								
				void Link( const std::string &parent, const std::string &child )
				{
					
					if ( parent.empty() )
						vml::os::Error("Object3d Instance %s  : Source Name cannot be null",ScreenName.c_str() );

					if ( child.empty() )
						vml::os::Error("Object3d Instance %S  : Dest Name cannot be null",ScreenName.c_str() );

					// find root node

					std::string ParentName=ScreenName+"\\"+vml::strings::StringUtils::TrimAndLower( parent );

					vml::models::Model3d* Parent=nullptr;

					for ( size_t i=0; i<Models.size(); ++i )
					{
						if ( ParentName==Models[i]->GetScreenName() ) 
						{
							Parent=Models[i]; 
							break; 
						}
					}

					// couldn't find root node

					if ( Parent==nullptr )
						vml::os::Error("Object3d Instance %s  : Cannot find parent model %s",ScreenName.c_str(),ParentName.c_str());

					// find child node

					std::string ChildName=ScreenName+"\\"+vml::strings::StringUtils::TrimAndLower( child );

					vml::models::Model3d* Child=nullptr;

					for ( size_t i=0; i<Models.size(); ++i )
					{
						if ( ChildName==Models[i]->GetScreenName() )
						{ 
							Child=Models[i]; 
							break;
						}
					}

					// couldn't find child node

					if ( Child==nullptr )
						vml::os::Error("Object3d Instance %s : Cannot find child model %s",ScreenName.c_str(),ChildName.c_str());	

					if ( Parent==Child ) 
						vml::os::Error("Object3d Instance %s : Cannot link same nodes",ScreenName.c_str());	

					//	os::Message::Trace("object :%s , parent : %s , child : %s\n",ScreenName.c_str(),ParentName.c_str(),ChildName.c_str() );

					// checks if node already exists  among children nodes , i do check 
					// both nodes to disallow cyclic links in the hierarchical tree 
					// note that the first object is always connected to the root
				
					if (Parent->GetChild(ChildName) != nullptr)
					{
						vml::os::Error("Object3d Instance  %s : Model ' %s ' is already child of ' %s '\n", ScreenName.c_str(), ChildName.c_str(), Parent->GetScreenName().c_str());
					}

					// check for yclic connections, this is a fatal error
					
					for ( size_t i=0; i<Child->GetChildCount(); ++i )
					{
						if ( Child->GetChild(i)->GetScreenName()==ParentName )
						{
							vml::os::Error( "Object3d Instance %s  : cyclic connections aren't allowed from ' %s ' to %s '\n",
								                  ScreenName.c_str(),
								                  Child->GetChild(i)->GetScreenName().c_str(),
								                  ParentName.c_str() );
						}
					}

					// link child to parent and parent to child

					Child->SetParent(Parent);
							
					Parent->Child.emplace_back ( Child );	
				
				}
				
				// -------------------------------------------------------------
				// finalize object

				Object3d* Finalize( const glm::vec3 &pos=glm::vec3(0,0,0),
					                const glm::vec3 &rot=glm::vec3(0,0,0),
									const glm::vec3 &scale=glm::vec3(1,1,1), 
									unsigned int flags= RENDER_SOLID )
				{
					
					if (Models.size() == 0)
						vml::os::Error("Object3d instance : Object %s , has no models attached", ScreenName.c_str());

					// check if models have attached shader

					for ( size_t i=0; i<Models.size(); ++i)
						if ( !Models[i]->HasShader())
							vml::os::Error("Object3d instance : Object %s , has no shader attached to model %s",ScreenName.c_str(),Models[i]->GetScreenName().c_str());

					// set bitflag

					Flags = flags;

					// model 0 is allowed to translate because it is the root for the entire object
			
					Models[0]->UnlockPosition();
					Models[0]->UnlockAngles();

					// if render mode is not set to solid or wire, sets wire as default state

					if (!vml::bits32::Get(Flags, RENDER_WIRE) && !vml::bits32::Get(Flags, RENDER_SOLID))
						SetDebugRenderWire();
					if ( vml::bits32::Get(Flags, RENDER_WIRE) && vml::bits32::Get(Flags, RENDER_SOLID))
						SetDebugRenderWire();

					// compute stack for transformation and rendering

					ComputeStack();

					// initial transformation

					if (vml::bits32::Get(Flags  , QUATERNIONS)) SetQuaternionRotation();
					if (vml::bits32::Get(Flags  , EULER)) SetEulerRotation();
					if (!vml::bits32::Get(Flags , QUATERNIONS) && !vml::bits32::Get(Flags, EULER)) SetEulerRotation();
					if (vml::bits32::Get(Flags  , QUATERNIONS) && vml::bits32::Get(Flags, EULER)) SetEulerRotation();

					// set finalized flag to true

					vml::bits32::SetToTrue(Flags, FINALIZED);

					// sets initial position according to object root model transform parameters

					OldScaling = scale;

					Scale(scale);
					SetAngles(rot);
					SetPosition(pos);
					Transform();
					
					// attach frustum to root model

					Frustum.AttachToModel(GetRootModel());

					Log.Out("Object", ScreenName.c_str(), "Finalized");
					
					// increase object instances and store id values for this object

					Id = ObjectInstanceCounter++;
					
					return this;
								
				}
				
				// -------------------------------------------------------------
				// transform objet to view

				void TransformToView(vml::views::View *View)
				{
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");

					vml::models::Model3d *model;

					// get View and projection matrices

					const glm::mat4 &P = View->GetProjection();
					const glm::mat4 &V = View->GetView();
		
					// transform graph using the breadth-first stack computed previously

					for (size_t i = 0; i < Models.size(); ++i)
					{

						// get child

						model = Stack[i];

						// concatenate v and p matrices

						model->MV  = V * model->M;
						model->MVP = P * model->MV;
						// floowing code is this transformation sequence 
						// using glm  marix lib
						
						//model->NV  = glm::mat3(glm::transpose(glm::inverse(model->MV)));
						
						float *NormalViewMatrix;
						float *ModelViewMatrix;
						float Determinant;
						
						// get normal matrix pointer
						
						NormalViewMatrix = glm::value_ptr(model->NV);

						// get model * view matrix
					
						ModelViewMatrix = glm::value_ptr(model->MV);

						// normal matrix is computed as the inverse transpose
						// of the model view matrix, this causes the 
						// first 3x3 order for this matrix is meant to be divided 
						// by each scaling factor along correspondig axes, so 
						// we need to unskew normal matrix

						Determinant= (+ ModelViewMatrix[0] * (ModelViewMatrix[5] * ModelViewMatrix[10] - ModelViewMatrix[6] * ModelViewMatrix[9])
								      - ModelViewMatrix[1] * (ModelViewMatrix[4] * ModelViewMatrix[10] - ModelViewMatrix[6] * ModelViewMatrix[8])
							  	      + ModelViewMatrix[2] * (ModelViewMatrix[4] * ModelViewMatrix[ 9] - ModelViewMatrix[5] * ModelViewMatrix[8]));

						if (Determinant > -vml::math::EPSILON && Determinant < vml::math::EPSILON) Determinant = 1.0f/vml::math::EPSILON;
							else Determinant = 1.0f / Determinant;

						NormalViewMatrix[0] = +(ModelViewMatrix[5] * ModelViewMatrix[10] - ModelViewMatrix[9] * ModelViewMatrix[6]) * Determinant;
						NormalViewMatrix[1] = -(ModelViewMatrix[4] * ModelViewMatrix[10] - ModelViewMatrix[8] * ModelViewMatrix[6]) * Determinant;
						NormalViewMatrix[2] = +(ModelViewMatrix[4] * ModelViewMatrix[ 9] - ModelViewMatrix[8] * ModelViewMatrix[5]) * Determinant;
						NormalViewMatrix[3] = -(ModelViewMatrix[1] * ModelViewMatrix[10] - ModelViewMatrix[9] * ModelViewMatrix[2]) * Determinant;
						NormalViewMatrix[4] = +(ModelViewMatrix[0] * ModelViewMatrix[10] - ModelViewMatrix[8] * ModelViewMatrix[2]) * Determinant;
						NormalViewMatrix[5] = -(ModelViewMatrix[0] * ModelViewMatrix[ 9] - ModelViewMatrix[8] * ModelViewMatrix[1]) * Determinant;
						NormalViewMatrix[6] = +(ModelViewMatrix[1] * ModelViewMatrix[ 6] - ModelViewMatrix[5] * ModelViewMatrix[2]) * Determinant;
						NormalViewMatrix[7] = -(ModelViewMatrix[0] * ModelViewMatrix[ 6] - ModelViewMatrix[4] * ModelViewMatrix[2]) * Determinant;
						NormalViewMatrix[8] = +(ModelViewMatrix[0] * ModelViewMatrix[ 5] - ModelViewMatrix[4] * ModelViewMatrix[1]) * Determinant;
						
					}
					
				}

				// -------------------------------------------------------------
				// transform pipeline for object
				// non recursive breadth-first tree traversal

				void Transform()
				{
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");

					vml::models::Model3d *Root;
					vml::models::Model3d *Parent;
					vml::models::Model3d *Child;
					float *ChildMatrix;
					float *ParentMatrix;
					float ParentScale[3];
					float InvParentScale[3];
					float denum;

					// get root model

					Root = Stack[0];

					// if model needs to be transformed
					// we perform the M matrix computation
					// else we use the M matrix from the previous
					// frame, which left the matrix itself unchanged

					// get parent matrix pointer

					ParentMatrix = glm::value_ptr(Root->M);
				
//					vml::os::Message::Trace("%d\n", Root->GetRotationMode());

					switch (Root->GetRotationMode())
					{
						case vml::models::Model3d::EULER:		Root->ComputeEulerMatrix();			break;
						case vml::models::Model3d::QUATERNIONS:	Root->ComputeQuaternionMatrix();	break;
						case vml::models::Model3d::POLAR:		Root->ComputePolarMatrix();			break;
						case vml::models::Model3d::CUSTOM:		/*custom matrix*/					break;
					}
					
					// compute oriented vectors
						
					// get right vector

					Root->Right.x = ParentMatrix[0];
					Root->Right.y = ParentMatrix[1];
					Root->Right.z = ParentMatrix[2];
					
					denum = Root->Right.x*Root->Right.x + Root->Right.y*Root->Right.y + Root->Right.z*Root->Right.z;

					if (denum < vml::math::EPSILON) denum = 1.0f / vml::math::EPSILON;
						else denum = 1.0f / sqrtf(denum);

					Root->OrientedBoundingBoxMetrics.x = 0.5f / denum;		// half width extents

					Root->Right.x *= denum;
					Root->Right.y *= denum;
					Root->Right.z *= denum;
					
					// get up vector

					Root->Up.x = ParentMatrix[4];
					Root->Up.y = ParentMatrix[5];
					Root->Up.z = ParentMatrix[6];
					
					denum = Root->Up.x*Root->Up.x + Root->Up.y*Root->Up.y + Root->Up.z*Root->Up.z;

					if (denum < vml::math::EPSILON) denum = 1.0f / vml::math::EPSILON;
						else denum = 1.0f / sqrtf(denum);

					Root->OrientedBoundingBoxMetrics.y = 0.5f / denum;		// half height extents

					Root->Up.x *= denum;
					Root->Up.y *= denum;
					Root->Up.z *= denum;
					
					// get forward vector

					Root->Forward.x = ParentMatrix[ 8];
					Root->Forward.y = ParentMatrix[ 9];
					Root->Forward.z = ParentMatrix[10];
					
					denum = Root->Forward.x*Root->Forward.x + Root->Forward.y*Root->Forward.y + Root->Forward.z*Root->Forward.z;

					if (denum < vml::math::EPSILON) denum = 1.0f / vml::math::EPSILON;
						else denum = 1.0f / sqrtf(denum);

					Root->OrientedBoundingBoxMetrics.z = 0.5f / denum;		// half depth extents

					Root->Forward.x *= denum;
					Root->Forward.y *= denum;
					Root->Forward.z *= denum;
					
					//Root->Right   = glm::normalize(Root->Right);
					//Root->Up      = glm::normalize(Root->Up);
					//Root->Forward = glm::normalize(Root->Forward);
						
					Stack[0]->TransformBoundingBoxes();

					// transform graph using the breadth-first stack computed previously

					for (size_t i = 1; i < Models.size(); ++i)
					{
						// get parent

						Parent = Stack[i]->GetParent();

						// get child

						Child = Stack[i];

						// if model needs to be transformed
						// we perform the M matrix computation
						// else we use the M matrix from the previous
						// frame, which left the matrix itself unchanged

						// get child matrix pointer

						ChildMatrix = glm::value_ptr(Child->M);

						switch (Child->GetRotationMode())
						{
							case vml::models::Model3d::EULER:		Child->ComputeEulerMatrix();		break;
							case vml::models::Model3d::QUATERNIONS:	Child->ComputeQuaternionMatrix();	break;
							case vml::models::Model3d::POLAR:		Child->ComputePolarMatrix();		break;
							case vml::models::Model3d::CUSTOM:		/*custom matrix*/					break;
						}
					
						// compute oriented vectors
						
						// rescale parent matrix , this is necessary
						// becasue of child-parent matrix multiplication
						// actually this performs a multiplicatiuon 
						// between the parent model matrix and the
						// inverse of its own scaling matrix

						// cache scaling factors

						ParentScale[0] = Parent->Scaling.x;
						ParentScale[1] = Parent->Scaling.y;
						ParentScale[2] = Parent->Scaling.z;

						InvParentScale[0] = 1.0f / ParentScale[0];
						InvParentScale[1] = 1.0f / ParentScale[1];
						InvParentScale[2] = 1.0f / ParentScale[2];

						// get parent matrix pointer

						ParentMatrix = glm::value_ptr(Parent->M);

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

						Child->M = Parent->M * Child->M;

						// compute oriented bounding box
						
						Child->TransformBoundingBoxes();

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

						// compute oriented vectors

						// get right vector

						Child->Right.x = ChildMatrix[0];
						Child->Right.y = ChildMatrix[1];
						Child->Right.z = ChildMatrix[2];

						denum = Child->Right.x*Child->Right.x + Child->Right.y*Child->Right.y + Child->Right.z*Child->Right.z;

						if (denum < vml::math::EPSILON) denum = 1.0f / vml::math::EPSILON;
						else denum = 1.0f / sqrtf(denum);

						Child->OrientedBoundingBoxMetrics.x = 0.5f / denum;			// half width extents

						Child->Right.x *= denum;
						Child->Right.y *= denum;
						Child->Right.z *= denum;

						// get up vector

						Child->Up.x = ChildMatrix[4];
						Child->Up.y = ChildMatrix[5];
						Child->Up.z = ChildMatrix[6];

						denum = Child->Up.x*Child->Up.x + Child->Up.y*Child->Up.y + Child->Up.z*Child->Up.z;

						if (denum < vml::math::EPSILON) denum = 1.0f / vml::math::EPSILON;
						else denum = 1.0f / sqrtf(denum);

						Child->OrientedBoundingBoxMetrics.y = 0.5f / denum;			// half height extents

						Child->Up.x *= denum;
						Child->Up.y *= denum;
						Child->Up.z *= denum;

						// get forward vector

						Child->Forward.x = ChildMatrix[8];
						Child->Forward.y = ChildMatrix[9];
						Child->Forward.z = ChildMatrix[10];

						denum = Child->Forward.x*Child->Forward.x + Child->Forward.y*Child->Forward.y + Child->Forward.z*Child->Forward.z;

						if (denum < vml::math::EPSILON) denum = 1.0f / vml::math::EPSILON;
						else denum = 1.0f / sqrtf(denum);

						Child->OrientedBoundingBoxMetrics.z = 0.5f / denum;

						Child->Forward.x *= denum;
						Child->Forward.y *= denum;
						Child->Forward.z *= denum;

						//	Child->Right   = glm::normalize(Child->Right);
						//	Child->Up      = glm::normalize(Child->Up);
						//	Child->Forward = glm::normalize(Child->Forward);

					}

					// compute bounding box for the entire object
					// basically iterate trhough all the object's models
					// and finds the lowest and farthest vertices for
					// each models' axis aligned bounding box

					AlignedBoundingBox[0].x =  FLT_MAX;
					AlignedBoundingBox[0].y =  FLT_MAX;
					AlignedBoundingBox[0].z =  FLT_MAX;

					AlignedBoundingBox[7].x = -FLT_MAX;
					AlignedBoundingBox[7].y = -FLT_MAX;
					AlignedBoundingBox[7].z = -FLT_MAX;

					const glm::vec3 *AaBbox;

					for (size_t i = 0; i < Models.size(); ++i)
					{

						AaBbox = Stack[i]->GetAlignedBoundingBox();

						if (AaBbox[0].x < AlignedBoundingBox[0].x) AlignedBoundingBox[0].x = AaBbox[0].x;
						if (AaBbox[0].y < AlignedBoundingBox[0].y) AlignedBoundingBox[0].y = AaBbox[0].y;
						if (AaBbox[0].z < AlignedBoundingBox[0].z) AlignedBoundingBox[0].z = AaBbox[0].z;

						if (AaBbox[7].x > AlignedBoundingBox[7].x) AlignedBoundingBox[7].x = AaBbox[7].x;
						if (AaBbox[7].y > AlignedBoundingBox[7].y) AlignedBoundingBox[7].y = AaBbox[7].y;
						if (AaBbox[7].z > AlignedBoundingBox[7].z) AlignedBoundingBox[7].z = AaBbox[7].z;

					}

					// create models's axis aligned bounding box
					// bounding box's extreme are stored in
					// 0,1,2,3 for the minimum vertex and
					// 28,29,30,31 for the maximum vertex 
					// note that the vertex is expressed in 
					// x,y,z,w components where the w component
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

					// compute extents for axis aligned bounding box

					BoundingBoxExtents.x = (AlignedBoundingBox[7].x - AlignedBoundingBox[0].x);
					BoundingBoxExtents.y = (AlignedBoundingBox[7].y - AlignedBoundingBox[0].y);
					BoundingBoxExtents.z = (AlignedBoundingBox[7].z - AlignedBoundingBox[0].z);

					// compute half extents for axis aligned bounding box

					BoundingBoxHalfExtents.x = BoundingBoxExtents.x*0.5f;
					BoundingBoxHalfExtents.y = BoundingBoxExtents.y*0.5f;
					BoundingBoxHalfExtents.z = BoundingBoxExtents.z*0.5f;

					// compute radius

					Radius = sqrtf(BoundingBoxHalfExtents.x*BoundingBoxHalfExtents.x +
							       BoundingBoxHalfExtents.y*BoundingBoxHalfExtents.y +
							       BoundingBoxHalfExtents.z*BoundingBoxHalfExtents.z);

					// compute oriented bounding box
					// the oriented bounding box is centered at root's center
					// 0-1 x axis
					// 0-3 y axis
					// 0-4 z axis
					
					glm::vec3 *AoBbox;
					float sizemx, sizemy, sizemz;
					float sizeMx, sizeMy, sizeMz;
					float dist;
					glm::vec3 p[8];
					
					// get obbox pointer

					AoBbox = Models[0]->OrientedBoundingBox;

					// gets i direction axis

					Right = AoBbox[1] - AoBbox[0];
					denum = Right.x*Right.x + Right.y*Right.y + Right.z*Right.z;
					if (denum < vml::math::EPSILON) denum = 1.0f / vml::math::EPSILON;
						else denum = 1.0f / sqrtf(denum);

					Right.x *= denum;
					Right.y *= denum;
					Right.z *= denum;

					// gets Up direction axis

					Up = AoBbox[3] - AoBbox[0];
					denum = Up.x*Up.x + Up.y*Up.y + Up.z*Up.z;
					if (denum < vml::math::EPSILON) denum = 1.0f / vml::math::EPSILON;
						else denum = 1.0f / sqrtf(denum);

					Up.x *= denum;
					Up.y *= denum;
					Up.z *= denum;

					// gets Forward direction axis

					Forward = AoBbox[4] - AoBbox[0];
					denum = Forward.x*Forward.x + Forward.y*Forward.y + Forward.z*Forward.z;
					if (denum < vml::math::EPSILON) denum = 1.0f / vml::math::EPSILON;
						else denum = 1.0f / sqrtf(denum);

					Forward.x *= denum;
					Forward.y *= denum;
					Forward.z *= denum;

					// gets oriented bounding box

					sizemx =  FLT_MAX;
					sizeMx = -FLT_MAX;
					sizemy =  FLT_MAX;
					sizeMy = -FLT_MAX;
					sizemz =  FLT_MAX;
					sizeMz = -FLT_MAX;

					for (size_t t = 0; t < Models.size(); ++t)
					{

						AoBbox = Models[t]->OrientedBoundingBox;

						p[0] = AoBbox[0] - BoundingBoxCenter;
						p[1] = AoBbox[1] - BoundingBoxCenter;
						p[2] = AoBbox[2] - BoundingBoxCenter;
						p[3] = AoBbox[3] - BoundingBoxCenter;
						p[4] = AoBbox[4] - BoundingBoxCenter;
						p[5] = AoBbox[5] - BoundingBoxCenter;
						p[6] = AoBbox[6] - BoundingBoxCenter;
						p[7] = AoBbox[7] - BoundingBoxCenter;

						dist = glm::dot(Right, p[0]); if (dist < sizemx) sizemx = dist; if (dist > sizeMx) sizeMx = dist;
						dist = glm::dot(Right, p[1]); if (dist < sizemx) sizemx = dist; if (dist > sizeMx) sizeMx = dist;
						dist = glm::dot(Right, p[2]); if (dist < sizemx) sizemx = dist; if (dist > sizeMx) sizeMx = dist;
						dist = glm::dot(Right, p[3]); if (dist < sizemx) sizemx = dist; if (dist > sizeMx) sizeMx = dist;
						dist = glm::dot(Right, p[4]); if (dist < sizemx) sizemx = dist; if (dist > sizeMx) sizeMx = dist;
						dist = glm::dot(Right, p[5]); if (dist < sizemx) sizemx = dist; if (dist > sizeMx) sizeMx = dist;
						dist = glm::dot(Right, p[6]); if (dist < sizemx) sizemx = dist; if (dist > sizeMx) sizeMx = dist;
						dist = glm::dot(Right, p[7]); if (dist < sizemx) sizemx = dist; if (dist > sizeMx) sizeMx = dist;

						dist = glm::dot(Up, p[0]); if (dist < sizemy) sizemy = dist; if (dist > sizeMy) sizeMy = dist;
						dist = glm::dot(Up, p[1]); if (dist < sizemy) sizemy = dist; if (dist > sizeMy) sizeMy = dist;
						dist = glm::dot(Up, p[2]); if (dist < sizemy) sizemy = dist; if (dist > sizeMy) sizeMy = dist;
						dist = glm::dot(Up, p[3]); if (dist < sizemy) sizemy = dist; if (dist > sizeMy) sizeMy = dist;
						dist = glm::dot(Up, p[4]); if (dist < sizemy) sizemy = dist; if (dist > sizeMy) sizeMy = dist;
						dist = glm::dot(Up, p[5]); if (dist < sizemy) sizemy = dist; if (dist > sizeMy) sizeMy = dist;
						dist = glm::dot(Up, p[6]); if (dist < sizemy) sizemy = dist; if (dist > sizeMy) sizeMy = dist;
						dist = glm::dot(Up, p[7]); if (dist < sizemy) sizemy = dist; if (dist > sizeMy) sizeMy = dist;

						dist = glm::dot(Forward, p[0]); if (dist < sizemz) sizemz = dist; if (dist > sizeMz) sizeMz = dist;
						dist = glm::dot(Forward, p[1]); if (dist < sizemz) sizemz = dist; if (dist > sizeMz) sizeMz = dist;
						dist = glm::dot(Forward, p[2]); if (dist < sizemz) sizemz = dist; if (dist > sizeMz) sizeMz = dist;
						dist = glm::dot(Forward, p[3]); if (dist < sizemz) sizemz = dist; if (dist > sizeMz) sizeMz = dist;
						dist = glm::dot(Forward, p[4]); if (dist < sizemz) sizemz = dist; if (dist > sizeMz) sizeMz = dist;
						dist = glm::dot(Forward, p[5]); if (dist < sizemz) sizemz = dist; if (dist > sizeMz) sizeMz = dist;
						dist = glm::dot(Forward, p[6]); if (dist < sizemz) sizemz = dist; if (dist > sizeMz) sizeMz = dist;
						dist = glm::dot(Forward, p[7]); if (dist < sizemz) sizemz = dist; if (dist > sizeMz) sizeMz = dist;

					}

					p[0] = sizemx * Right;
					p[1] = sizemy * Up;
					p[2] = sizemz * Forward;
					p[3] = sizeMx * Right;
					p[4] = sizeMy * Up;
					p[5] = sizeMz * Forward;

					OrientedBoundingBox[0].x = p[0].x + p[1].x + p[2].x + BoundingBoxCenter.x;
					OrientedBoundingBox[0].y = p[0].y + p[1].y + p[2].y + BoundingBoxCenter.y;
					OrientedBoundingBox[0].z = p[0].z + p[1].z + p[2].z + BoundingBoxCenter.z;

					OrientedBoundingBox[1].x = p[3].x + p[1].x + p[2].x + BoundingBoxCenter.x;
					OrientedBoundingBox[1].y = p[3].y + p[1].y + p[2].y + BoundingBoxCenter.y;
					OrientedBoundingBox[1].z = p[3].z + p[1].z + p[2].z + BoundingBoxCenter.z;

					OrientedBoundingBox[2].x = p[3].x + p[4].x + p[2].x + BoundingBoxCenter.x;
					OrientedBoundingBox[2].y = p[3].y + p[4].y + p[2].y + BoundingBoxCenter.y;
					OrientedBoundingBox[2].z = p[3].z + p[4].z + p[2].z + BoundingBoxCenter.z;

					OrientedBoundingBox[3].x = p[0].x + p[4].x + p[2].x + BoundingBoxCenter.x;
					OrientedBoundingBox[3].y = p[0].y + p[4].y + p[2].y + BoundingBoxCenter.y;
					OrientedBoundingBox[3].z = p[0].z + p[4].z + p[2].z + BoundingBoxCenter.z;

					OrientedBoundingBox[4].x = p[0].x + p[1].x + p[5].x + BoundingBoxCenter.x;
					OrientedBoundingBox[4].y = p[0].y + p[1].y + p[5].y + BoundingBoxCenter.y;
					OrientedBoundingBox[4].z = p[0].z + p[1].z + p[5].z + BoundingBoxCenter.z;

					OrientedBoundingBox[5].x = p[3].x + p[1].x + p[5].x + BoundingBoxCenter.x;
					OrientedBoundingBox[5].y = p[3].y + p[1].y + p[5].y + BoundingBoxCenter.y;
					OrientedBoundingBox[5].z = p[3].z + p[1].z + p[5].z + BoundingBoxCenter.z;

					OrientedBoundingBox[6].x = p[3].x + p[4].x + p[5].x + BoundingBoxCenter.x;
					OrientedBoundingBox[6].y = p[3].y + p[4].y + p[5].y + BoundingBoxCenter.y;
					OrientedBoundingBox[6].z = p[3].z + p[4].z + p[5].z + BoundingBoxCenter.z;

					OrientedBoundingBox[7].x = p[0].x + p[4].x + p[5].x + BoundingBoxCenter.x;
					OrientedBoundingBox[7].y = p[0].y + p[4].y + p[5].y + BoundingBoxCenter.y;
					OrientedBoundingBox[7].z = p[0].z + p[4].z + p[5].z + BoundingBoxCenter.z;
				
					// transform colliders

					for (size_t i = 0; i < EllipsoidColliders.size(); ++i)
					{
						EllipsoidColliders[i]->Transform();
					}

					// if object has frusutm compute it,
					// frustum is always attached to root model 

					if (vml::bits32::Get(Flags, HASFRUSTUM))
					{
						Frustum.ComputeFrustum();
					}

				}
				
				//------------------------------------------------------------------
				// setters
				
				void SetCullingFlags( int mode )
				{
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");

					switch ( mode ) 
					{
						case 0 : 
								 vml::bits32::SetToTrue(  Flags,FRUSTUM_OUT ); 
								 vml::bits32::SetToFalse( Flags,FRUSTUM_IN );
								 vml::bits32::SetToFalse( Flags,FRUSTUM_INTERSECTED );
						break;

						case 1 : 
								 vml::bits32::SetToTrue(  Flags,FRUSTUM_IN ); 
								 vml::bits32::SetToFalse( Flags,FRUSTUM_OUT );
								 vml::bits32::SetToFalse( Flags,FRUSTUM_INTERSECTED );
						break;
					
						case 2 : 
								 vml::bits32::SetToTrue(  Flags,FRUSTUM_INTERSECTED ); 
								 vml::bits32::SetToFalse( Flags,FRUSTUM_OUT );
								 vml::bits32::SetToFalse( Flags,FRUSTUM_IN );
						break;

						default :
								 vml::os::Error("Allowed culling flags for object are 0,1,2"); 
						break;
					}
				}
				
				//------------------------------------------------------------------
				// getters

				// -----------------------------------------------------------------
				// bounding box functions 

				bool AreAABoundingBoxModelsVisible() const
				{
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");

					for (size_t i = 0; i < Models.size(); ++i)
						if (!Models[i]->IsAABoundingBoxVisible()) return false;
					return true;
				}

				bool IsAABoundingBoxVisible() const
				{
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");

					return vml::bits32::Get(Flags, DRAW_AABBOX);
				}

				bool IsAOBoundingBoxVisible() const
				{
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");

					return vml::bits32::Get(Flags, DRAW_AOBBOX);
				}

				const glm::vec3 *GetAlignedBoundingBox() const
				{
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");

					return AlignedBoundingBox;
				}

				const glm::vec3 *GetOrientedBoundingBox() const
				{
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");

					return OrientedBoundingBox;
				}

				const glm::vec3 &GetBoundingBoxCenter() const
				{
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");

					return BoundingBoxCenter;
				}

				const glm::vec3 &GetBoundingBoxHalfExtents() const
				{
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");

					return BoundingBoxHalfExtents;
				}

				const glm::vec3 &GetBoundingBoxExtents() const
				{
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");

					return BoundingBoxExtents;
				}

				void SetAABoundingBoxToTrue()
				{
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");

					vml::bits32::SetToTrue(Flags, DRAW_AABBOX);
				}

				void SetAABoundingBoxToFalse()
				{
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");

					vml::bits32::SetToFalse(Flags, DRAW_AABBOX);
				}

				void SetModelsBoundingBoxToTrue()
				{
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");

					for (size_t i = 0; i < Models.size(); ++i)
						Models[i]->SetAABoundingBoxToTrue();
				}

				void SetModelsBoundingBoxToFalse()
				{
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");

					for (size_t i = 0; i < Models.size(); ++i)
						Models[i]->SetAABoundingBoxToFalse();
				}

				void SetAOBoundingBoxToTrue()
				{
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");

					vml::bits32::SetToTrue(Flags, DRAW_AOBBOX);
				}

				void SetAOBoundingBoxToFalse()
				{
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");

					vml::bits32::SetToFalse(Flags, DRAW_AOBBOX);
				}

				// -----------------------------------------------------------------
				// bounding sphere functions 

				void SetBoundingSphereToTrue()
				{
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");

					vml::bits32::SetToTrue(Flags, DRAW_BSPHERE);
				}

				void SetBoundingSphereToFalse()
				{
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");

					vml::bits32::SetToFalse(Flags, DRAW_BSPHERE);
				}

				bool IsBoundingSphereVisible() const
				{
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");

					return vml::bits32::Get(Flags, DRAW_BSPHERE);
				}

				// -----------------------------------------------------------------
				// hovering functions 

				bool IsHovered() const
				{
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");

					return vml::bits32::Get(Flags, HOVERED);
				}

				bool IsSelected() const
				{
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");

					return vml::bits32::Get(Flags, SELECTED);
				}

				bool IsFinalized() const
				{
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");

					return vml::bits32::Get(Flags, FINALIZED);
				}

				bool IsRenderModeWire() const
				{
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");

					return vml::bits32::Get(Flags, RENDER_WIRE);
				}

				bool IsRenderModeSolid() const
				{
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");

					return vml::bits32::Get(Flags, RENDER_SOLID);
				}

				int GetCullingFlags() const
				{
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");

					if ( vml::bits32::Get( Flags,FRUSTUM_OUT ) ) return FRUSTUM_OUT;
					if ( vml::bits32::Get( Flags,FRUSTUM_IN ) ) return FRUSTUM_IN;
					if ( vml::bits32::Get( Flags,FRUSTUM_INTERSECTED ) ) return FRUSTUM_INTERSECTED;
					
					// we never get here 
					
					return -1;
				}
			
				bool IsFileNameSet()
				{
					return FileName.size() != 0;
				}
				
				bool IsObjectInFrustum()
				{
					return vml::bits32::Get(Flags, FRUSTUM_IN);
				}

				bool IsObjectOutOfFrustum()
				{
					return vml::bits32::Get(Flags, FRUSTUM_OUT);
				}

				bool IsObjectIntersectedByFrustum()
				{
					return vml::bits32::Get(Flags, FRUSTUM_INTERSECTED);
				}
				
				void SetFileName(const std::string &filename)
				{
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");
					if ( filename.size()==0)
						vml::os::Error("Filename cannot be null");

					FileName = vml::strings::StringUtils::TrimAndLower(filename);
				}
				
				size_t GetModelsCount() const 
				{
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");

					return Models.size(); 
				}				
				
				const std::string &GetScreenName() const 
				{
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");

					return ScreenName; 
				}		
				
				const std::string &GetFileName() const 
				{
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");

					return FileName; 
				}
				
				unsigned int GetFlags() const 
				{
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");

					return Flags; 
				}
				
				unsigned int GetId() const
				{
					return Id;
				}

				float GetRadius() const 
				{
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");

					return Radius; 
				}
			
				float GetDiameter() const
				{
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");

					return Radius*2.0f;
				}
				
				int GetDebugRenderMode() const
				{
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");

					if (vml::bits32::Get(Flags, RENDER_SOLID)) return RENDER_SOLID;
					else return RENDER_WIRE;
				}

				const std::string &GetObjectType() const 
				{
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");

					return ObjectType; 
				}

				static unsigned int GetObjectInstanceCounter()
				{
					return ObjectInstanceCounter;		
				}

				//------------------------------------------------------------------
				// physics getters

				float			  GetMass() const { return Mass;  }
				void			  SetMass(float magnitude) { Force.Magnitude = magnitude; }
				vml::math::Force &GetForce() { return Force; }
				vml::math::Force &GetRetroactiveForce() { return ForceRb; }
				glm::vec3		 &GetAccelleration() { return Accelleration; }
				glm::vec3		 &GetVelocity() { return Velocity; }
				float			  GetRestitutionFactor() const { return RestitutionFactor; }
		
				//------------------------------------------------------------------
				// gets model by screen name
				
				vml::models::Model3d *GetModel( const std::string &text )
				{
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");
					
					//create screenname string as :  Object/Model

					std::string modelscreenname=ScreenName + "\\" +  vml::strings::StringUtils::TrimAndLower(text);
			
					// do a fucking linear search

					for ( size_t i=0; i<Models.size(); ++i )
					{
						if ( modelscreenname==Models[i]->GetScreenName() )
						{
							return Models[ i ];
						}
					}

					// if we get here, exit with an error
						
					vml::os::Error("Object3d Instance %s : cannot find %s",ScreenName.c_str(), modelscreenname.c_str() );
				
					return nullptr;
				}
				
				//------------------------------------------------------------------
				// drops model to floor ( 0 position in y axis )
				
				void DropToFloor()
				{
					Models[0]->SetPosition(glm::vec3(0, Models[0]->GetBoundingBoxHalfExtents().y,0));
				}
			
				void DropToFloor(float height)
				{
					Models[0]->SetPosition(glm::vec3(0, height+Models[0]->GetBoundingBoxHalfExtents().y, 0));
				}

				//------------------------------------------------------------------
				// gets model by position
				
				vml::models::Model3d *GetModel( size_t pos )
				{
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");

					return Models[pos];
				}
				
				int GetModelId(vml::models::Model3d *model)
				{
					for (size_t i = 0; i < Models.size(); ++i)
						if (Models[i] == model) return (int)i;
					return -1;
				}

				//------------------------------------------------------------------
				// gets root model, which is always the first model
				// position of the entire model is related to the root model

				vml::models::Model3d *GetRootModel()
				{
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");

					return Models[0];
				}
				
				//------------------------------------------------------------------
				// move root's model 
				// for finer control see models' class

				void Move( const glm::vec3 &disp ) 
				{ 
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");

					Models[0]->Move(disp); 
				}
				
				void Move( float dx,float dy,float dz ) 
				{ 
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");

					Models[0]->Move(dx,dy,dz); 
				}
				
				void MoveX( float dx ) 
				{ 
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");

					Models[0]->MoveX(dx);
				}
				
				void MoveY( float dy ) 
				{ 
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");

					Models[0]->MoveY(dy); 
				}
				
				void MoveZ( float dz ) 
				{ 
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");

					Models[0]->MoveZ(dz); 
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

				//------------------------------------------------------------------
				// setting position
				// for finer control see models' class

				void SetPosition( const glm::vec3 &pos )
				{ 
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");

					Models[0]->SetPosition(pos);
				}
				
				void SetPosition( float px,float py,float pz ) 
				{ 
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");

					Models[0]->SetPosition(px,py,pz);
				}
				
				void SetPositionX( float px )
				{
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");

					Models[0]->SetPositionX(px);
				}
				
				void SetPositionY( float py )
				{ 
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");

					Models[0]->SetPositionY(py);
				}
				
				void SetPositionZ( float pz ) 
				{ 
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");

					Models[0]->SetPositionZ(pz);
				}
				
				void ResetPosition() 
				{ 
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");

					for ( size_t i=0; i<Models.size(); ++i ) 
						Models[i]->ResetPosition();
				}
				
				//------------------------------------------------------------------
				// rotate model if its not restricted to angular limits
				// for finer control see models' class
				
				void SetAngles( const glm::vec3 &angles ) 
				{ 
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");

					Models[0]->SetAngles(angles); 
				}
				
				void SetAngles( float yaw,float pitch,float roll )
				{ 
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");

					Models[0]->SetAngles(yaw,pitch,roll);
				}
				
				// ---------------------------------------------------------------
				// set rotation mode

				void SetQuaternionRotation()
				{
					for (size_t i = 0; i < Models.size(); ++i)
						Models[i]->SetQuaternionRotation();
					vml::bits32::SetToTrue(Flags, QUATERNIONS);
					vml::bits32::SetToFalse(Flags, EULER);
				}

				void SetEulerRotation()
				{
					for (size_t i = 0; i < Models.size(); ++i)
						Models[i]->SetEulerRotation();
					vml::bits32::SetToFalse(Flags, QUATERNIONS);
					vml::bits32::SetToTrue(Flags, EULER);
				}

				void SetFrustumToTrue()
				{
					vml::bits32::SetToTrue(Flags, HASFRUSTUM);
				}

				void SetFrustumToFalse()
				{
					vml::bits32::SetToFalse(Flags, HASFRUSTUM);
				}

				bool HasFrustum() const
				{
					return vml::bits32::Get(Flags, HASFRUSTUM);
				}

				bool IsRotationModeQuaternions() const
				{
					return vml::bits32::Get(Flags, QUATERNIONS);
				}

				bool IsRotationModeEuler() const
				{
					return vml::bits32::Get(Flags, EULER);
				}

				int GetRotationMode() const
				{
					if (vml::bits32::Get(Flags, QUATERNIONS)) return QUATERNIONS;
					else return EULER;
				}
								
				//------------------------------------------------------------------
				//

				const glm::vec3 &GetPosition() const 
				{
					return Models[0]->GetPosition(); 
				}
	
				const glm::vec3 &GetScaling() const
				{
					return Scaling;
				}
				
				const glm::vec3 GetAngles() const
				{
					return glm::vec3(Models[0]->GetAngles());
				}

				//------------------------------------------------------------------
				// rotate model if its not restricted to angular limits
				// for finer control see models' class

				void Rotate( const glm::vec3 &angles ) 
				{
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");
					
					Models[0]->Rotate(angles); 
				}
				
				void Rotate( float yaw,float pitch,float roll ) 
				{
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");
					
					Models[0]->Rotate(yaw,pitch,roll); 
				}
				
				void RotateYaw( float angle )
				{
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");
					
					Models[0]->RotateYaw(angle); 
				}
				
				void RotatePitch( float angle )
				{
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");
					
					Models[0]->RotatePitch(angle); 
				}
				
				void RotateRoll( float angle ) 
				{
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");
					
					Models[0]->RotateRoll(angle); 
				}
				
				void ResetRotation()
				{
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");
					
					for ( size_t i=0; i<Models.size(); ++i ) 
						Models[i]->ResetRotation(); 
				}

				//-----------------------------------------------------------------
				// scale object

				void Scale( const glm::vec3 &scale )
				{
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");

					for (size_t i = 0; i < Models.size(); ++i)
					{

						Models[i]->Scaling *= scale;
						Models[i]->OldScaling = Models[i]->Scaling;
						Models[i]->Position *= scale;
						Models[i]->OldPosition = Models[i]->Position;
					}

					Models[0]->Position /= scale;
					Models[0]->OldPosition = Models[0]->Position;
					Scaling *=scale;

				}

				void Scale(const float scale)
				{
					Scale(glm::vec3(scale, scale, scale));
				}

				void ResetScale()
				{
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");

					glm::vec3 scalefactor = OldScaling;
						
					scalefactor /= Scaling;

//					vml::os::Message::Trace("Current Scaling : %f %f %f\n", Scaling.x, Scaling.y, Scaling.z);
//					vml::os::Message::Trace("OldScaling : %f %f %f\n", OldScaling.x, OldScaling.y, OldScaling.z);
//					vml::os::Message::Trace("Scale Factor : %f %f %f\n", scalefactor.x, scalefactor.y, scalefactor.z);

					Scale(scalefactor);

					Scaling = OldScaling;

				}

				//-------------------------------------------------------------

				void ResetForces()
				{
					Accelleration     = glm::vec3(0, 0, 0);
					Velocity          = glm::vec3(0, 0, 0);
					Mass              = 1.0f;
					Force.Magnitude   = 1.0f;
					Force.Direction   = glm::vec3(0, 0, 0);
					ForceRb.Magnitude = 0.25f;
					ForceRb.Direction = glm::vec3(0, 0, 0);
				}

				//-------------------------------------------------------------
				// set current model

				vml::models::Model3d *SetCurrentModel(vml::models::Model3d *model)
				{
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");
					if ( !model )
						vml::os::Error("Model pointer is null");

					for (CurrentModel = 0; CurrentModel < Models.size(); ++CurrentModel)
					{
						if (model == Models[CurrentModel])
						{
							for (size_t i = 0; i < Models.size(); ++i)
								Models[i]->SetSelectedToFalse();
							Models[CurrentModel]->SetSelectedToTrue();
							return Models[CurrentModel];
						}
					}

					return nullptr;
				}

				//-------------------------------------------------------------
				// get current model
			
				vml::models::Model3d *GetCurrentModel()
				{
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");
					if ( CurrentModel!=-1)
						return Models[CurrentModel];
					return nullptr;
				}
				
				//-------------------------------------------------------------
				// increases currentmodel index and get model's pointer

				vml::models::Model3d *GetNextModel()
				{
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");
			
					for (size_t i = 0; i < Models.size(); ++i)
						Models[i]->SetSelectedToFalse();
					CurrentModel++;
					int size=(int)Models.size()-1;
					if ( CurrentModel>size ) CurrentModel=size;
					Models[CurrentModel]->SetSelectedToTrue();
					return Models[CurrentModel];
				}

				//-------------------------------------------------------------
				// decreases currentmodel index and get model's pointer

				vml::models::Model3d *GetPrevModel()
				{
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");
					
					for (size_t i = 0; i < Models.size(); ++i)
						Models[i]->SetSelectedToFalse();
					CurrentModel--;
					if ( CurrentModel<=0 ) CurrentModel=0;
					Models[CurrentModel]->SetSelectedToTrue();
					return Models[CurrentModel];
				}

				//-------------------------------------------------------------
				// set model to wire 

				void SetDebugRenderWire()
				{
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");

					for (size_t i = 0; i < Models.size(); ++i)
						Models[i]->SetDebugRenderWire();

					// set wireframe flag to true
					// set solid rendering flag to true

					vml::bits32::SetToTrue(Flags, RENDER_WIRE);
					vml::bits32::SetToFalse(Flags, RENDER_SOLID);
				}

				//-------------------------------------------------------------
				// set model to wire 

				void SetDebugRenderSolid()
				{
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");

					for (size_t i = 0; i < Models.size(); ++i)
						Models[i]->SetDebugRenderSolid();

					// set wireframe flag to true
					// set solid rendering flag to true

					vml::bits32::SetToTrue(Flags, RENDER_SOLID);
					vml::bits32::SetToFalse(Flags, RENDER_WIRE);
				}

				//-------------------------------------------------------------
				// set selection / hovering

				void SetSelectedToTrue(const unsigned int childrentoo)
				{
					
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");

					vml::bits32::SetToTrue(Flags, SELECTED);

					if (childrentoo != 0 && childrentoo != CHILDRENTOO)
						vml::os::Error("Set flag for children");
					
					if (childrentoo == CHILDRENTOO)
					{
						for (size_t i = 0; i < Models.size(); ++i)
						{
							Models[i]->SetSelectedToTrue();
						}
					}
					
				}

				void SetSelectedToFalse(const unsigned int childrentoo)
				{
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");

					vml::bits32::SetToFalse(Flags, SELECTED);
				
					if (childrentoo != 0 && childrentoo != CHILDRENTOO)
						vml::os::Error("Set flag for children");

					if (childrentoo == CHILDRENTOO)
					{
						for (size_t i = 0; i < Models.size(); ++i)
						{
							Models[i]->SetSelectedToFalse();
						}
					}
				}

				void SetHoveredToTrue(const unsigned int childrentoo)
				{
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");

					vml::bits32::SetToTrue(Flags, HOVERED);
		
					if (childrentoo != 0 && childrentoo != CHILDRENTOO)
						vml::os::Error("Set flag for children");

					if (childrentoo == CHILDRENTOO)
					{
						for (size_t i = 0; i < Models.size(); ++i)
						{
							Models[i]->SetHoveredToTrue();
						}
					}
				}

				void SetHoveredToFalse(const unsigned int childrentoo)
				{
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");

					vml::bits32::SetToFalse(Flags, HOVERED);
		
					if (childrentoo != 0 && childrentoo != CHILDRENTOO)
						vml::os::Error("Set flag for children");

					if (childrentoo == CHILDRENTOO)
					{
						for (size_t i = 0; i < Models.size(); ++i)
						{
							Models[i]->SetHoveredToFalse();
						}
					}
				}

				//-------------------------------------------------------------
				// set model selection / hovering
				
				void SelectAllModels()
				{
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");

					for (size_t i = 0; i < Models.size(); ++i)
						Models[i]->SetSelectedToTrue();
				}

				void UnselectAllModels()
				{
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");

					for (size_t i = 0; i < Models.size(); ++i)
						Models[i]->SetSelectedToFalse();
				}
			
				//-------------------------------------------------------------
				// print tree 
				
				const std::string PrintTree()
				{
					if (!vml::bits32::Get(Flags, FINALIZED))
						vml::os::Error("Object is not finalized");
					std::string text;
					text = "Object3d\n{\n";
					DumpTreeRecursive(text, Models[0], 1);
					text += "\n}";
					return text;
				}
				
				//-------------------------------------------------------------
				// construtor / destructor

				Object3d( const std::string &screenname )
				{
					ScreenName    =  vml::strings::StringUtils::TrimAndLower(screenname);
					FileName	  =  "";
					Flags		  =  0;
					Stack		  =  nullptr;
					CurrentModel  = -1;
					Radius		  =  0;
					Scaling		  = glm::vec3(1, 1, 1);
					Right		  = glm::vec3(1, 0, 0);
					Up            = glm::vec3(0, 1, 0);
					Forward       = glm::vec3(0, 0, 1);
					OldScaling	  = Scaling;
					ObjectType    =  "Object";
					Id			  =  0;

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

					Force.Magnitude   = 10.0f;
					ForceRb.Magnitude = 0.001f;
					Mass			  = 1.0f;
					Force.Direction   = glm::vec3(0, 0, 0);
					ForceRb.Direction = glm::vec3(0, 0, 0);
					Accelleration     = glm::vec3(0, 0, 0);
					Velocity          = glm::vec3(0, 0, 0);
					RestitutionFactor = 1.0f;

					Log.Out("Object","Creating new object",ScreenName.c_str());
				}

				~Object3d()
				{
					ReleaseAll();
					
					Log.Out("Object","Releasing instance of Object3d",ScreenName.c_str());
				}
		
		};

	}	// end of namespace meshes

}	// end of namespace vml 

