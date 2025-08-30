#pragma once

namespace fa2040
{
	////////////////////////////////////////////////////////////////////////////////

	class LandingPad
	{

		private:
			
			// --------------------------------------------------------------
			// animation states

			static const unsigned int LOOK_AROUND_0			= 0;
			static const unsigned int WAVE_0				= 1;
			static const unsigned int LOOK_AROUND_1			= 2;
			static const unsigned int IDLE3					= 3;
			static const unsigned int IDLE4					= 4;
			static const unsigned int RUN0					= 5;
			static const unsigned int RUN1					= 6;
			static const unsigned int GO_BACK_TO_PREV_STATE = 7;
			static const unsigned int RUN_TOWARDS_COPTER	= 8;

			// ------------------------------------------------------------------
			// 

			vml::geo3d::collisions::MTV		    *MTVSArray;
			int									 MTVSs;
			int									 MTVSCount;
			vml::octree::OctreeCollisionSurface  CollisionSurfaces[2];
			vml::objects::Object3d			    *Object;
			vml::models::Model3d			    *RootModel;
			std::vector <fa2040::Scientist*>     Scientists;
			glm::vec3							 P0;
			glm::vec3							 P1;
			glm::vec3							 P2;
			glm::vec3							 P3;
			bool							     TheChoiceHasBeenMade;
			float								 SquaredResetRadius;
			float							     HitSpeedLimit;

			// ------------------------------------------------------------------
			// 
			
			void DisplaceScientists()
			{
						
				// scientist do not bump into each other

				size_t n = Scientists.size();;

				for (size_t j = 0; j < n; ++j)
				{
					fa2040::Scientist* sci = Scientists[j];

					glm::vec3 cj = sci->RootModel->GetPosition();

					for (size_t i = j + 1; i < n; ++i)
					{

						fa2040::Scientist* sci = Scientists[i];

						glm::vec3 ci = sci->RootModel->GetPosition();

						glm::vec3 d = ci - cj;

						float l = sqrtf(d.x*d.x + d.y*d.y + d.z*d.z);

						if (l > -vml::math::EPSILON && l < vml::math::EPSILON)
							l = vml::math::EPSILON;

						float r = l - 2* sci->Radius;

						if (r < 0)
						{

							l = 1.0f / l;

							d.x *= l;
							d.y *= l;
							d.z *= l;

							sci->RootModel->SetPosition(ci - d * r);

						}

					}
				}

				for (size_t j = 0; j < n; ++j)
				{
					CheckBorder(Scientists[j]);
				}
				
			}
			
			// -------------------------------------------------------------------
			//
			
			void RotateScientistToors(fa2040::Scientist *sci, const glm::vec3 &copterpos)
			{

				float angle = sci->Angle;
				glm::vec3 u = sci->RootModel->GetPosition() - copterpos;
				glm::vec3 v = sci->RootModel->GetForwardVector();
				float da = 0.125f;
				float dw = u.x*v.z - u.z*v.x;

				if (dw < 0) angle += da;
				else
					angle -= da;

				sci->RootModel->SetAngles(0, angle, 0);
				sci->Angle = angle;

			}

			// -------------------------------------------------------------------
			//

			int CheckBorder(fa2040::Scientist* sci)
			{
				glm::vec3 ci = sci->RootModel->GetPosition();
				float radius = sci->Radius;
				float f = 1.5f;

				float dx0 = P1.x - ci.x + radius * f;
				float dx1 = P3.x - ci.x - radius * f;
				float dz0 = P0.z - ci.z + radius * f;
				float dz1 = P2.z - ci.z - radius * f;

				if (dx0 > 0)
				{
					sci->RootModel->SetPosition(glm::vec3(P1.x + radius * f, ci.y, ci.z));
					return 1;
				}

				if (dx1 < 0)
				{
					sci->RootModel->SetPosition(glm::vec3(P3.x - radius * f, ci.y, ci.z));
					return 1;
				}

				if (dz0 > 0)
				{
					sci->RootModel->SetPosition(glm::vec3(ci.x, ci.y, P0.z + radius * f));
					return 1;
				}

				if (dz1 < 0)
				{
					sci->RootModel->SetPosition(glm::vec3(ci.x, ci.y, P2.z - radius * f));
					return 1;
				}

				return 0;
			}
			
			// -------------------------------------------------------------------
			//

			void FindNearestScientist(const glm::vec3 &copterpos, const bool landed)
			{
				// if copter has landed, then find nearest scineitist

				if (!TheChoiceHasBeenMade)
				{
					if (landed)
					{
						// find nearest scientsits to copter

						fa2040::Scientist* nearestsci = nullptr;

						float lmax = FLT_MAX;

						for (size_t i = 0; i < Scientists.size(); ++i)
						{
							fa2040::Scientist* sci = Scientists[i];

							if (sci->Boarded==fa2040::Scientist::ONPAD )
							{
								if ( sci->AnimState == LOOK_AROUND_0 ||
									 sci->AnimState == LOOK_AROUND_1 ||
									 sci->AnimState == WAVE_0		 ||
									 sci->AnimState == IDLE3		 ||
									 sci->AnimState == IDLE4 )
								{
									sci->TheChosen = false;
									sci->AnimState = sci->PushedAnimState;

									glm::vec3 d = sci->RootModel->GetPosition() - copterpos;

									float l = glm::length(d);

									if (l < lmax)
									{
										if (sci->AnimState == 0 || sci->AnimState == 1 || sci->AnimState == 2)
										{
											nearestsci = sci;
											lmax = l;
										}
									}
								}
							}
						}

						if (nearestsci)
						{
							nearestsci->TheChosen = true;
							TheChoiceHasBeenMade = true;
							nearestsci->AnimState = RUN_TOWARDS_COPTER;
						}

					}
				}
			}

		public:
		
			// -------------------------------------------------------------------

			vml::objects::Object3d	*Get3DObject()
			{
				return Object;
			}
			
			vml::models::Model3d *GetRootModel()
			{
				return RootModel;
			}
			
			// -------------------------------------------------------------------
			// Object creation

			void CreateObject(const std::string &gameprojectdir, const std::string &screenname)
			{
				
				int rendermode = vml::models::Model3d::RENDER_SOLID;
				int lighttype = vml::shaders::GlShaderProgram::PBR_POINT_LIGHT;

				Object = new vml::objects::Object3d(screenname);

				//		rendermode = vml::models::Model3d::RENDER_WIRE;

				RootModel = Object->AddModel("body",
											 "fa2040\\mainbase\\panel.3df",
											 glm::vec3(0, 0, 0),
											 glm::vec3(0, 0, 0),
											 glm::vec3(1, 1, 1),
											 vml::models::Model3d::RENDER_SOLID,
											 vml::shaders::GlShaderProgram::PBR_POINT_LIGHT);

				// finalize object

				Object->Finalize(glm::vec3(0, 0, 0), glm::vec3(0, 0, 0), glm::vec3(20, 20, 20));

				Object->SetPosition(0, 0, 0);
				
				// add scientist

				vml::ObjectManager->Add(Object);
			
				// create collision surrfaces mtv array

				MTVSArray = new vml::geo3d::collisions::MTV[MTVSs];
				MTVSCount = 0;
				
				// add scientits

				glm::vec3 lpos = RootModel->GetPosition();
				
				for (size_t k = 0; k < 16; ++k)
				{
					std::string name = Object->GetScreenName()+"_scientist_" + vml::strings::StringConverter::FromIntToString(k);
					
					fa2040::Scientist*s = new fa2040::Scientist();
					
					s->CreateObject("projectdir", name);

					int f = 20;
					int max =  f;
					int min = -f;
					int range = max - min +1;
					int numx = rand() % range-f;
					int numz = rand() % range-f;

					s->RootModel->SetPosition(numx+lpos.x, lpos.y+s->GetRadius(), numz+lpos.z);
					
					Scientists.emplace_back(s);
						
				}

				for (size_t i = 0; i < Scientists.size(); ++i)
				{
					Scientists[i]->AnimState = rand() % 5; // random state between 0 and 4 , see above for details
				}

				
			}
			
			// -------------------------------------------------------------------
			// Since scientsits are separated object, they need to be moved along the 
			// landing pad objects, becasue scientists are NOT landing pad children

			void MoveScientists(const glm::vec3 &disp)
			{
				for (size_t i = 0; i < Scientists.size(); ++i)
					Scientists[i]->Object->Move(disp);
			}

			// -------------------------------------------------------------------
			//
			
			void ResetSpheres()
			{
				
				TheChoiceHasBeenMade = false;

				glm::vec3 lpos = RootModel->GetPosition();

				for (size_t i = 0; i < Scientists.size(); ++i)
				{
					fa2040::Scientist *sci = Scientists[i];

					if ( sci->Boarded==fa2040::Scientist::ONPAD )
					{
						int f = 20;
						int max = f;
						int min = -f;
						int range = max - min + 1;
						int numx = rand() % range - f;
						int numz = rand() % range - f;

						sci->RootModel->SetPosition(numx + lpos.x, lpos.y + sci->GetRadius(), numz + lpos.z);
						sci->Object->SetAngles(0, 0, 0);
						sci->Angle = 0;
						sci->AnimState = 0;
						sci->PushedAnimState = 0;
						sci->ResetAnimations();
						sci->TheChosen = false;
						sci->Boarded = fa2040::Scientist::ONPAD;
					}
				}

				for (size_t i = 0; i < Scientists.size(); ++i)
				{
					Scientists[i]->AnimState = rand() % 5; // random state between 0 and 4 , see above for details
				}

			}
			
			// -------------------------------------------------------------------

			void Controller(vml::views::View *view, fa2040::CleoCopter *player)
			{
				const glm::vec3& copterpos = player->Get3DObject()->GetRootModel()->GetPosition();

				for (size_t i = 0; i < Scientists.size(); ++i)
				{

					fa2040::Scientist* sci = Scientists[i];
					
					if (sci->Boarded == fa2040::Scientist::ONCOPTER)
					{
						sci->RootModel->SetPosition(copterpos);
					
						vml::DebugRender.DrawSphere(view,sci->Object, vml::colors::Red);
					}

				}

				if (!Object->IsObjectInFrustum() && !Object->IsObjectIntersectedByFrustum())
				{
				//	vml::DebugRender.DrawSphere(player->Get3DObject(), vml::colors::Red, view);
					return;
				}
				else
				{
				//	vml::DebugRender.DrawSphere(player->Get3DObject(), vml::colors::Green, view);
				}

				// debug drawing
				
				// for (size_t i = 0; i < Scientists.size(); ++i)
				// {
				//		if (Scientists[i]->TheChosen)
				//		{
				//			vml::DebugRender.DrawSphere(Scientists[i]->Object->GetRootModel()->GetPosition(), Scientists[i]->Object->GetRootModel()->GetRadius() * 2, vml::colors::Green, view);
				//		}
				//
				//		if (Scientists[i]->Boarded && !Scientists[i]->AirBorne)
				//		{
				//			vml::DebugRender.DrawSphere(Scientists[i]->Object->GetRootModel()->GetPosition(), Scientists[i]->Object->GetRootModel()->GetRadius() * 2, vml::colors::Red, view);
				//		}
				//
				//		if (Scientists[i]->Boarded && Scientists[i]->AirBorne)
				//		{
				//			vml::DebugRender.DrawSphere(Scientists[i]->Object->GetRootModel()->GetPosition(), Scientists[i]->Object->GetRootModel()->GetRadius() * 2, vml::colors::Yellow, view);
				//		}
				//	}
				//
				//	for (size_t i = 0; i < Scientists.size(); ++i)
				//	{
				//		vml::DebugRender.DrawModelForwardVector(Scientists[i]->RootModel, view);
				//	}
		
				//	vml::DebugRender.DrawLine(player->Get3DObject()->GetPosition(), RootModel->GetPosition(), vml::colors::Red, vml::colors::Red, view);

				// if player is well far away, scientist wil reposition towards the center of the landing pad

				glm::vec3 dist = player->Get3DObject()->GetPosition() - RootModel->GetPosition();

				if (dist.x*dist.x + dist.y*dist.y + dist.z*dist.z > SquaredResetRadius)
				{
				//	vml::DebugRender.DrawSphere(player->Get3DObject(), vml::colors::Green, view);
				//	vml::DebugRender.DrawSphere(RootModel->GetPosition(), SquaredResetRadius,vml::colors::Red, view);
					ResetSpheres();
				}
				
				// compute collision surfaces

				const glm::vec3 *AABBOX = RootModel->GetAlignedBoundingBox();

				CollisionSurfaces[0].P0 = AABBOX[2];
				CollisionSurfaces[0].P1 = AABBOX[3];
				CollisionSurfaces[0].P2 = AABBOX[6];
				CollisionSurfaces[0].N = glm::normalize(glm::cross(CollisionSurfaces[0].P1 - CollisionSurfaces[0].P0, CollisionSurfaces[0].P2 - CollisionSurfaces[0].P0));
				CollisionSurfaces[0].Visited = 0;

				CollisionSurfaces[1].P0 = AABBOX[2];
				CollisionSurfaces[1].P1 = AABBOX[6];
				CollisionSurfaces[1].P2 = AABBOX[7];
				CollisionSurfaces[1].N = glm::normalize(glm::cross(CollisionSurfaces[1].P1 - CollisionSurfaces[1].P0, CollisionSurfaces[1].P2 - CollisionSurfaces[1].P0));
				CollisionSurfaces[1].Visited = 0;

				// create planes around landing pad

				P0 = CollisionSurfaces[0].P0;
				P1 = CollisionSurfaces[0].P1;
				P2 = CollisionSurfaces[0].P2;
				P3 = CollisionSurfaces[1].P2;

				const float copterradius = player->GetRootModel()->GetRadius();
				const bool landed = player->HasLanded();
				
				// process sceintist action using finite machine state

				for (size_t i = 0; i < Scientists.size(); ++i)
				{
					
					fa2040::Scientist* sci = Scientists[i];

					if ( sci->Boarded==fa2040::Scientist::ONPAD)
					{
						// update scientist position

						glm::vec3 ci = sci->RootModel->GetPosition();
						sci->RootModel->SetPosition(glm::vec3(ci.x, ci.y, ci.z));

						// distance from copter to scientist

						glm::vec3 d = ci - copterpos;
						float l = glm::length(d);
						sci->Dir = glm::normalize(d);

						bool r = l - copterradius - sci->Radius < 0.0f;

						int timing = rand() % 30;

						// idle state

						if (sci->AnimState == LOOK_AROUND_0)
						{
							RotateScientistToors(sci, copterpos);

							if (sci->Animations[sci->NEUTRAL_TO_LOOK_AROUND].Play2(timing))
							{
								sci->AnimState = WAVE_0;
								sci->PushedAnimState = sci->AnimState;
								sci->ResetAnimations();
							}

							if (r)
							{
								sci->AnimState = RUN0;
								sci->PushedAnimState = sci->AnimState;
								sci->ResetAnimations();
							}

						}

						if (sci->AnimState == WAVE_0)
						{
							RotateScientistToors(sci, copterpos);

							if (sci->Animations[sci->NEUTRAL_TO_WAVE].Play2(timing))
							{
								sci->AnimState = LOOK_AROUND_1;
								sci->PushedAnimState = sci->AnimState;
								sci->ResetAnimations();
							}

							if (r)
							{
								sci->AnimState = RUN0;
								sci->PushedAnimState = sci->AnimState;
								sci->ResetAnimations();
							}

						}

						if (sci->AnimState == LOOK_AROUND_1)
						{
							RotateScientistToors(sci, copterpos);

							if (sci->Animations[sci->NEUTRAL_TO_LOOK_AROUND].Play2(timing))
							{
								sci->AnimState = IDLE3;
								sci->PushedAnimState = sci->AnimState;
								sci->ResetAnimations();
							}

							if (r)
							{
								sci->AnimState = RUN0;
								sci->PushedAnimState = sci->AnimState;
								sci->ResetAnimations();
							}

						}

						if (sci->AnimState == IDLE3)
						{
							if (sci->Animations[sci->NEUTRAL_TO_SEATED].Play2(timing))
							{
								sci->AnimState = IDLE4;
								sci->PushedAnimState = sci->AnimState;
								sci->ResetAnimations();
							}
						}

						if (sci->AnimState == IDLE4)
						{
							if (sci->Animations[sci->SEATED_TO_NEUTRAL].Play2(timing))
							{
								sci->AnimState = LOOK_AROUND_0;
								sci->PushedAnimState = sci->AnimState;
								sci->ResetAnimations();
							}
						}

						// start to run

						if (sci->AnimState == RUN0)
						{
							sci->Angle = atan2(sci->Dir.x, sci->Dir.z + 0.5f)*vml::math::RADTODEG;
							sci->RootModel->SetAngles(0, sci->Angle, 0);

							if (!CheckBorder(sci))
							{
								sci->Pos = sci->RootModel->GetPosition();
								sci->Dir.y = 0;
								sci->Pos += sci->Dir*sci->Speed;
								sci->RootModel->SetPosition(sci->Pos);
							}

							if (sci->Animations[sci->NEUTRAL_TO_RUN].Play2(0))
							{
								sci->AnimState = GO_BACK_TO_PREV_STATE;
								sci->PushedAnimState = sci->AnimState;
								sci->ResetAnimations();
							}

						}

						// continous run

						if (sci->AnimState == RUN1)
						{
							// add a slight eps to atan to avoid abrupt chsagnes in direction

							sci->Angle = atan2(sci->Dir.x, sci->Dir.z + 0.5f)*vml::math::RADTODEG;
							sci->RootModel->SetAngles(0, sci->Angle, 0);

							//	glm::vec3 p0 = sci->RootModel->GetTransformedPosition();
							//	vml::DebugRender.DrawArrow(p0, p0 + 5.0f*sci->RootModel->GetForwardVector(), vml::colors::Red, view);

							if (!CheckBorder(sci))
							{
								sci->Pos = sci->RootModel->GetPosition();
								sci->Dir.y = 0;
								sci->Pos += sci->Dir*sci->Speed;
								sci->RootModel->SetPosition(sci->Pos);
							}

							if (sci->Animations[sci->RUNNING].Play2(0))
							{
								sci->AnimState = GO_BACK_TO_PREV_STATE;
								sci->PushedAnimState = sci->AnimState;
								sci->ResetAnimations();
							}

						}

						// stop and go back to idle state

						if (sci->AnimState == GO_BACK_TO_PREV_STATE)
						{
							RotateScientistToors(sci, copterpos);

							if (sci->Animations[sci->RUNNING_TO_STOP].Play2(0))
							{
								sci->AnimState = LOOK_AROUND_0;
								sci->PushedAnimState = sci->AnimState;
								sci->ResetAnimations();
							}
						}

						// continous run towards hely

						if (sci->AnimState == RUN_TOWARDS_COPTER)
						{
							RotateScientistToors(sci, copterpos);

							sci->Pos = sci->RootModel->GetPosition();
							sci->Dir.y = 0;
							sci->Pos -= sci->Dir*sci->Speed;
							sci->RootModel->SetPosition(sci->Pos);

							// if distance is less than a teshold, scientsti has 
							// boarded the hely

							if (landed)
							{
								l = sci->Dir.x*sci->Dir.x + sci->Dir.z*sci->Dir.z;

								if (l < 0.05f)
								{
									sci->RootModel->SetPositionY(sci->RootModel->GetPosition().y + 0.25f);
								//	vml::os::Trace("%f\n", sci->RootModel->GetPosition().y);
								}

								if (l < 0.01f)
								{

									sci->TheChosen = false;
									sci->Boarded = fa2040::Scientist::ONCOPTER;
									sci->AnimState = 500;
									TheChoiceHasBeenMade = false;
									sci->RootModel->SetInvisibleToTrue();	// set scientist invisible to avoid sticking out of copter

									// scale scientist to avoid them sticking out 

									//	sci->RootModel->Scaling *= 0.5f;
									
									// push scientist on top of stack
									// to notify he/she has been boarded
									// to the stack inside the copter class

									if (player->ScientistStack.Push(sci))
									{
										vml::os::Trace("added %d\n", player->ScientistStack.Size());
									}

								}
							}
							else
							{
								sci->TheChosen = false;
								sci->Boarded = fa2040::Scientist::ONPAD;
								sci->AnimState = sci->PushedAnimState;
								// if scientist is about to climb up and copter suddenly
								// raise away , put scientist back on ground
								sci->RootModel->SetPositionY(RootModel->GetPosition().y + sci->GetRadius());
								TheChoiceHasBeenMade = false;
							}

							if (sci->Animations[sci->RUNNING].Play2(0))
							{
								sci->AnimState = RUN_TOWARDS_COPTER;
								sci->ResetAnimations();
							}

						}

					}
				}

				// if there is enough room in the copter
				// if copter has landed, then find nearest scineitist

				if (!player->ScientistStack.IsFull())
				{
					FindNearestScientist(copterpos, landed);
				}

			}
			
			// ----------------------------------------------------------------
			// find node(s) the players is in

			bool ResolvePlayerCollisions(vml::views::View *view,fa2040::CleoCopter *player)
			{

				// if players is outside bounding sphere landing pad , exit

				glm::vec3 dp = player->GetRootModel()->GetPosition() - Object->GetBoundingBoxCenter();
				float rp = player->Get3DObject()->GetRadius() + Object->GetRadius();

				if (dp.x * dp.x + dp.y * dp.y + dp.z * dp.z - rp * rp > 0)
					return 0;

			//	vml::DebugRender.DrawSphere(Object->GetBoundingBoxCenter(), Object->GetRadius() * 2, vml::colors::Red, view);
			//	vml::DebugRender.DrawSphere(player->GetRootModel(), vml::colors::Gray, view);

				// perform collision against copter and collision surfaces

				const glm::vec3 *AABBOX = RootModel->GetAlignedBoundingBox();

				CollisionSurfaces[0].P0 = AABBOX[2];
				CollisionSurfaces[0].P1 = AABBOX[3];
				CollisionSurfaces[0].P2 = AABBOX[6];
				CollisionSurfaces[0].N = glm::normalize(glm::cross(CollisionSurfaces[0].P1 - CollisionSurfaces[0].P0, CollisionSurfaces[0].P2 - CollisionSurfaces[0].P0));
				CollisionSurfaces[0].Visited = 0;

				CollisionSurfaces[1].P0 = AABBOX[2];
				CollisionSurfaces[1].P1 = AABBOX[6];
				CollisionSurfaces[1].P2 = AABBOX[7];
				CollisionSurfaces[1].N = glm::normalize(glm::cross(CollisionSurfaces[1].P1 - CollisionSurfaces[1].P0, CollisionSurfaces[1].P2 - CollisionSurfaces[1].P0));
				CollisionSurfaces[1].Visited = 0;

				// clear mtv

				MTVSCount = 0;

				vml::geo3d::collisions::EllipsoidCollider *collider = nullptr;

				vml::objects::Object3d *object = player->Get3DObject();

				vml::geo3d::collisions::MTV &mtv = player->Mtv;

				// if player has an mtv whose structure is still non empty
				// means that the player has collided with the surface level
				// perform collision and exit 

				if (mtv.HasContactPoints)
				{
					//	vml::os::Trace("has contact\n");
					player->FuckingEmitSparks(view);
					mtv.Distance = 0.0f;
					mtv.Normal = glm::vec3(0, 0, 0);
					mtv.ContactPoint = glm::vec3(0, 0, 0);
					mtv.SurfaceNormal = glm::vec3(0, 0, 0);
					mtv.HasContactPoints = false;
					return 0;
				}
				
				// check collison between colliders and every collision surfaces

				int lastsurface = -1;

				// check collison between colliders and every collision surfaces

				for (size_t j = 0; j < object->GetEllipsoidCollidersCount(); ++j)
				{
					collider = object->GetEllipsoidCollider(j);

//					vml::DebugRender.DrawColliderEllipsoid(collider, view);
					
					// axis oriented used to compute collision detection
					// ellipsoid has the same axis whose object is 
					// attached to 

					glm::vec3 pos = collider->GetPosition();
					glm::vec3 right = collider->GetRightVector();
					glm::vec3 up = collider->GetUpVector();
					glm::vec3 fwd = collider->GetForwardVector();
					glm::vec3 radii = collider->GetRadii();

					for (size_t i = 0; i < 2; ++i)
					{
						// test surface if its nto visited

						if (!CollisionSurfaces[i].Visited)
						{

							// clean mtv

							mtv.Distance = 0.0f;
							mtv.Normal = glm::vec3(0, 0, 0);
							mtv.ContactPoint = glm::vec3(0, 0, 0);
							mtv.SurfaceNormal = glm::vec3(0, 0, 0);
							mtv.HasContactPoints = false;

							// ellipsoid triangle collision

							if (vml::geo3d::collisions::TriangleEllipsoidCollision( pos, right, up, fwd,
																					radii,
																					CollisionSurfaces[i].P0,
																					CollisionSurfaces[i].P1,
																					CollisionSurfaces[i].P2,
																					CollisionSurfaces[i].N,
																					mtv))
							{
								//	if (MTVSCount > 2)
								//		vml::os::Error("Exceeded mtvs count");

								//	vml::DebugRender.DrawColliderEllipsoid(collider, view);

								//	vml::DebugRender.DrawTriangle(CollisionSurfaces[i].P0,
								//								CollisionSurfaces[i].P1,
								//								CollisionSurfaces[i].P2,
								//								vml::colors::Yellow,
								//								view);

								lastsurface = i;

								CollisionSurfaces[i].Visited = 1;
								MTVSArray[MTVSCount].P0 = CollisionSurfaces[i].P0;
								MTVSArray[MTVSCount].P1 = CollisionSurfaces[i].P1;
								MTVSArray[MTVSCount].P2 = CollisionSurfaces[i].P2;
								MTVSArray[MTVSCount] = mtv;
								MTVSArray[MTVSCount].Collider = collider;
								MTVSCount++;

							}

						}

					}
					
				}

				// clear the surfaces flag

				for (size_t i = 0; i < 2; ++i)
					CollisionSurfaces[i].Visited = 0;

				// choose minimum mtv

				if (MTVSCount > 0)
				{
					
					float mindist = MTVSArray[0].Distance;
					int minid = 0;

					for (size_t i = 1; i < MTVSCount; ++i)
						if (MTVSArray[i].Distance < mindist) { mindist = MTVSArray[i].Distance; minid = i; }
					
					mtv.Distance = MTVSArray[minid].Distance*1.1f;
					mtv.P0 = MTVSArray[minid].P0;
					mtv.P1 = MTVSArray[minid].P1;
					mtv.P2 = MTVSArray[minid].P2;
					mtv.Normal = MTVSArray[minid].Normal;
					mtv.SurfaceNormal = MTVSArray[minid].SurfaceNormal;
					mtv.ContactPoint = MTVSArray[minid].ContactPoint;
					mtv.Collider = MTVSArray[minid].Collider;
					mtv.HasContactPoints = true;

					//  restrict movement to xy plane

					glm::vec3 &Velocity = object->GetVelocity();

					float speed = Velocity.x*Velocity.x + Velocity.y*Velocity.y + Velocity.z*Velocity.z;

					object->Move(glm::vec3(mtv.Distance*mtv.Normal.x, mtv.Distance*mtv.Normal.y, 0));

					// velocity is bound to xy plane

					Velocity = mtv.SurfaceNormal *  glm::length(Velocity) * object->GetRestitutionFactor()*1.0f;
					Velocity.z = 0.0f;

					// flag copter as landed

					if (mtv.Collider == player->GetLandingGearCollider())
					{
					//	vml::DebugRender.DrawColliderEllipsoid(mtv.Collider, view);

						if (player->IsLAndingGearUp())
						{
							if (speed < HitSpeedLimit)
							{
								player->SetLandedToTrue();
								Velocity = glm::vec3(0, 0, 0);
							}
							else
							{
								if (mtv.SurfaceNormal.x > 0) player->SetBumpFlag(fa2040::CleoCopter::BUMP_RIGHT);
								if (mtv.SurfaceNormal.x < 0) player->SetBumpFlag(fa2040::CleoCopter::BUMP_LEFT);
								if (mtv.SurfaceNormal.y > 0) player->SetBumpFlag(fa2040::CleoCopter::BUMP_UP);
								if (mtv.SurfaceNormal.y < 0) player->SetBumpFlag(fa2040::CleoCopter::BUMP_DOWN);
							}
						}
						if (speed > HitSpeedLimit)
						{
							if (mtv.SurfaceNormal.x > 0) player->SetBumpFlag(fa2040::CleoCopter::BUMP_RIGHT);
							if (mtv.SurfaceNormal.x < 0) player->SetBumpFlag(fa2040::CleoCopter::BUMP_LEFT);
							if (mtv.SurfaceNormal.y > 0) player->SetBumpFlag(fa2040::CleoCopter::BUMP_UP);
							if (mtv.SurfaceNormal.y < 0) player->SetBumpFlag(fa2040::CleoCopter::BUMP_DOWN);
						}

					}
					if (speed > HitSpeedLimit)
					{
						if (mtv.SurfaceNormal.x > 0) player->SetBumpFlag(fa2040::CleoCopter::BUMP_RIGHT);
						if (mtv.SurfaceNormal.x < 0) player->SetBumpFlag(fa2040::CleoCopter::BUMP_LEFT);
						if (mtv.SurfaceNormal.y > 0) player->SetBumpFlag(fa2040::CleoCopter::BUMP_UP);
						if (mtv.SurfaceNormal.y < 0) player->SetBumpFlag(fa2040::CleoCopter::BUMP_DOWN);
					}

					return 1;
				}
				
				return 0;

			}
			
			// --------------------------------------
			// ctor

			LandingPad()
			{
				
				Object    = nullptr;
				RootModel = nullptr;
				MTVSArray = nullptr;
				MTVSCount = 0;
				MTVSs     = 2;
				TheChoiceHasBeenMade=false;
				SquaredResetRadius = 10000.0f*5;
				HitSpeedLimit = 50;

			}

			~LandingPad()
			{
				
				if (MTVSArray) { delete MTVSArray; MTVSArray = nullptr; }
				for (size_t i = 0; i < Scientists.size(); ++i)
					delete Scientists[i];
				
			}

	};

}
