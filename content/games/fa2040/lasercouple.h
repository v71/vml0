#pragma once

namespace fa2040
{

	class LaserCouple
	{
		private:

			// models

			vml::objects::Object3d *Object;
			vml::models::Model3d   *StartModel;
			vml::models::Model3d   *EndModel;
			float					TurnOnPeriod;
			float					TurnOffPeriod;
			float					LaserTimePeriod;
			float					LaserSize;
			int					    LaserState;

			// colliders

			vml::geo3d::collisions::EllipsoidCollider *FrontCollider;
			vml::geo3d::collisions::EllipsoidCollider *RearCollider;
			vml::geo3d::collisions::ApproximatedEllipsoid ApproxCollider;

			// overlays

			vml::overlays::TexturedCylinder  *LaserFlash;

			// hit animation control

			bool									   HitAnimState;
			int										   HitAnimCounter;
			int										   HitAnimIterations;
			
		public:

			// -------------------------------------------------------------------

			bool									   Interdicted;

			// -------------------------------------------------------------------
			// getters

			vml::objects::Object3d				   *Get3DObject()	const { return Object; }
			vml::models::Model3d				   *GetStartModel()	const { return StartModel; }
			vml::models::Model3d				   *GetEndModel()	const { return EndModel; }
			vml::models::Model3d				   *GetRootModel()	const { return Object->GetRootModel(); }

			// -------------------------------------------------------------------

			void CreateObject(const std::string &gameprojectdir, const std::string &screenname,float h)
			{

				Object = new vml::objects::Object3d(screenname);

				int rendermode = vml::models::Model3d::RENDER_SOLID;
				int lighttype = vml::shaders::GlShaderProgram::PBR_POINT_LIGHT;

				//		rendermode = vml::models::Model3d::RENDER_WIRE;

				StartModel = Object->AddModel("start",
												"fa2040\\laser\\uberlaser2.3df",
												glm::vec3(0, 0, 0),
												glm::vec3(0, 0, 0),
												glm::vec3(1, 1, 1),
												rendermode,
												lighttype);

				EndModel = Object->AddModel("end",
											"fa2040\\laser\\uberlaser2.3df",
											glm::vec3(h, 0, 0),
											glm::vec3(0, -180, 0),
											glm::vec3(1, 1, 1),
											rendermode,
											lighttype);
				
				// attach each object to each other

				Object->Link("start", "end");
	
				// finalize object

				float f = 5;
				float px = EndModel->GetPosition().x*f *0.5f;

				Object->Finalize(glm::vec3(0, 0, 0), glm::vec3(0, 0, 90), glm::vec3(1, 1, 1));
				Object->Scale(f);

				//Object->SetAABoundingBoxToTrue();

				vml::ObjectManager->Add(Object);

				//  add colliders

				FrontCollider = Object->AddEllipsoidCollider(StartModel, glm::vec3(-9, 0, 0), glm::vec3(34*4.5, 60, 40));
				RearCollider  = Object->AddEllipsoidCollider(EndModel, glm::vec3(-9, 0, 0), glm::vec3(34*4.5, 60, 40));

				// add overlays

				// laser cone

				float s = 8*1.5f;

				LaserFlash = new vml::overlays::TexturedCylinder();
				LaserFlash->Create(8,"drone\\scanninglaser", "fa2040\\cleocopter\\laser10.png");
				LaserFlash->AttachModel(StartModel);
				LaserFlash->Scaling = glm::vec3(px * 2, s, s);
				LaserFlash->Position = glm::vec3(px, 0, 0);
				LaserFlash->Rotation = glm::vec3(90, 0, 0);
				LaserFlash->Visible = 1;
				LaserFlash->UsePivot = 0;

				// add it to overlays manager

				vml::OverlaysManager->Add(LaserFlash);

			}

			// -------------------------------------------------------------------------------------

			void Controller4(vml::views::View *view, float deltatime)
			{
				float px = EndModel->GetPosition().x;
				
				if ( !Interdicted )
				{

					if (LaserState == 0)
					{
						LaserFlash->Visible = 1;

						if (LaserTimePeriod > TurnOnPeriod)
						{
							LaserState = 1;
							LaserTimePeriod = 0;
						}

					}

					if (LaserState == 1)
					{
						LaserFlash->Visible = 0;

						if (LaserTimePeriod > TurnOffPeriod)
						{
							LaserState = 0;
							LaserTimePeriod = 0;
						}

					}
				
				}
				else
				{
					LaserFlash->Visible = 0;
					LaserTimePeriod = 0;
				}

				LaserTimePeriod += deltatime;

			}

			// ----------------------------------------------------------

			bool ProcessCollision(vml::views::View *view, fa2040::CleoCopter *player)
			{
				float r0, r1,rd,l;
				glm::vec3 d;

				vml::geo3d::collisions::MTV &mtv = player->Mtv;

				r1 = player->Get3DObject()->GetRadius()*0.5f;
				r0 = Object->GetRadius();

				d= Object->GetBoundingBoxCenter()- player->Get3DObject()->GetPosition();
				
				rd = r0 + r1;

				if (d.x*d.x + d.y*d.y + d.z*d.z > rd*rd)
					return 0;

				// if player has an mtv whose structure is still non empty
				// means that the player has collided with the surface level
				// perform collision and exit 
				
				///////////////////////////////////////////////////////////////////////////////////////
				// DA TESTARE //
				///////////////////////////////////////////////////////////////////////////////////////

				/*
				if (mtv.HasContactPoints)
				{
					player->FuckingEmitSparks();
					mtv.Distance = 0.0f;
					mtv.Normal = glm::vec3(0, 0, 0);
					mtv.ContactPoint = glm::vec3(0, 0, 0);
					mtv.SurfaceNormal = glm::vec3(0, 0, 0);
					mtv.HasContactPoints = false;
					return 0;
				}
				*/
				// collision between starting laser

				r0 = StartModel->GetRadius();

				d = StartModel->GetTransformedPosition() - player->Get3DObject()->GetPosition();

				//	vml::DebugRender.DrawSphere(Object, vml::colors::Red, view);
				//	vml::DebugRender.DrawSphere(player->Get3DObject(), vml::colors::Red, view);
				//	vml::DebugRender.DrawColliderEllipsoid(FrontCollider, view);
				//	vml::DebugRender.DrawColliderEllipsoid(player->GetFrontCollider(), view);

				// squared distance comparison

				l = d.x*d.x + d.y*d.y + d.z*d.z;

				rd = r0 + r1;

				if (l < rd*rd)
				{
			//		vml::DebugRender.DrawColliderEllipsoid(FrontCollider, view);
								
				//	float d0 = sqrtf(l) - rd;

				//	if (d0 < -vml::math::EPSILON || d0 > vml::math::EPSILON)
					{

						if (ApproxCollider.Transform(FrontCollider->GetPosition(),
													 FrontCollider->GetRightVector(),
													 FrontCollider->GetUpVector(),
													 FrontCollider->GetForwardVector(),
													 FrontCollider->GetRadii(),
													 player->GetFrontCollider()->GetPosition(),
													 player->GetFrontCollider()->GetRightVector(),
													 player->GetFrontCollider()->GetUpVector(),
													 player->GetFrontCollider()->GetForwardVector(),
													 player->GetFrontCollider()->GetRadii(),
													 mtv))
						{


							//  restrict movement to xy plane

							player->Get3DObject()->Move(glm::vec3(mtv.Distance*mtv.Normal.x, mtv.Distance*mtv.Normal.y, 0));

							glm::vec3 &Velocity = player->Get3DObject()->GetVelocity();

							// velocity is bound to xy plane

							Velocity = mtv.SurfaceNormal *  glm::length(Velocity) * player->Get3DObject()->GetRestitutionFactor()*1.5f;
							Velocity.z = 0.0f;

							// resolve bump animation using normal direction

							// if you want to bump if a velocity is over a trheshold, comment out this

							//	if (Velocity.x*Velocity.x + Velocity.y*Velocity.y + Velocity.z*Velocity.z > 500)
							{
								if (mtv.SurfaceNormal.x > 0) player->SetBumpFlag(fa2040::CleoCopter::BUMP_RIGHT);
								if (mtv.SurfaceNormal.x < 0) player->SetBumpFlag(fa2040::CleoCopter::BUMP_LEFT);
								if (mtv.SurfaceNormal.y > 0) player->SetBumpFlag(fa2040::CleoCopter::BUMP_UP);
								if (mtv.SurfaceNormal.y < 0) player->SetBumpFlag(fa2040::CleoCopter::BUMP_DOWN);
							}

							return 1;
						}
					}
				}

				// collision between end laser

				r0 = EndModel->GetRadius();

				d = EndModel->GetTransformedPosition() - player->Get3DObject()->GetPosition();

				//				vml::DebugRender.DrawSphere(player->Get3DObject(), vml::colors::Red, view);
				//				vml::DebugRender.DrawSphere(EndModel, vml::colors::Red, view);
				//				vml::DebugRender.DrawColliderEllipsoid(RearCollider, view);
				//				vml::DebugRender.DrawColliderEllipsoid(player->GetRearCollider(), view);

				// squared distance comparison

				l = d.x*d.x + d.y*d.y + d.z*d.z;

				rd = r0 + r1;

				if (l < rd * rd)
				{
			//		vml::DebugRender.DrawColliderEllipsoid(RearCollider, view);

					vml::geo3d::collisions::MTV &mtv = player->Mtv;

				//	float d0 = sqrtf(l) - rd;

				//	if (d0 < -vml::math::EPSILON || d0 > vml::math::EPSILON)
					{

						if (ApproxCollider.Transform(RearCollider->GetPosition(),
									 			     RearCollider->GetRightVector(),
												     RearCollider->GetUpVector(),
												     RearCollider->GetForwardVector(),
												     RearCollider->GetRadii(),
												     player->GetFrontCollider()->GetPosition(),
												     player->GetFrontCollider()->GetRightVector(),
												     player->GetFrontCollider()->GetUpVector(),
												     player->GetFrontCollider()->GetForwardVector(),
												     player->GetFrontCollider()->GetRadii(),
												     mtv))
						{


							//  restrict movement to xy plane

							player->Get3DObject()->Move(glm::vec3(mtv.Distance*mtv.Normal.x, mtv.Distance*mtv.Normal.y, 0));

							glm::vec3 &Velocity = player->Get3DObject()->GetVelocity();

							// velocity is bound to xy plane

							Velocity = mtv.SurfaceNormal *  glm::length(Velocity) * player->Get3DObject()->GetRestitutionFactor()*1.5f;
							Velocity.z = 0.0f;

							// resolve bump animation using normal direction

		//					float speed = Velocity.x*Velocity.x + Velocity.y*Velocity.y + Velocity.z*Velocity.z;
		//					vml::os::Trace("%f\n", speed);

							// if you want to bump if a velocity is over a trheshold, comment out this

							//	if (Velocity.x*Velocity.x + Velocity.y*Velocity.y + Velocity.z*Velocity.z > 500)
							{
								if (mtv.SurfaceNormal.x > 0) player->SetBumpFlag(fa2040::CleoCopter::BUMP_RIGHT);
								if (mtv.SurfaceNormal.x < 0) player->SetBumpFlag(fa2040::CleoCopter::BUMP_LEFT);
								if (mtv.SurfaceNormal.y > 0) player->SetBumpFlag(fa2040::CleoCopter::BUMP_UP);
								if (mtv.SurfaceNormal.y < 0) player->SetBumpFlag(fa2040::CleoCopter::BUMP_DOWN);
							}

							return 1;
						}
					}
				}
								
				if (LaserFlash->Visible == 1)
				{
					const glm::vec3 *aabbox = LaserFlash->GetAlignedBoundingBox();
					
					// restrict bounding box a little bit and halve the player radius size

					if (vml::geo3d::intersections::AABBoxVsSphere(aabbox[0]+glm::vec3(10,0,0),
																  aabbox[7]-glm::vec3(10,0,0),
																  player->GetRootModel()->GetPosition(),
																  player->GetRootModel()->GetRadius()*0.5f) != vml::geo3d::intersections::SPHERE_OUTSIDE_AABBOX)
					{

					//	vml::DebugRender.DrawSphere(player->GetRootModel()->GetPosition(), player->GetRootModel()->GetRadius() * 2, vml::colors::Red, view);
						
	//					float dy = 1.50f;
						float da = 45.0f*vml::math::DEGTORAD;
						int r = rand() % 2;
//						float dx = player->GetRootModel()->GetRightVector().x;

						if (r == 0)
						{
						//	player->GetRootModel()->MoveY(dy);
							player->GetRootModel()->RotateYaw(da);
							player->GetRootModel()->RotatePitch(da);
							glm::vec3 disp=player->GetRootModel()->GetPosition();
							float px = player->GetRootModel()->GetPosition().x;
							if (px > aabbox[7].x) disp.x=aabbox[7].x;
							if (px < aabbox[0].x) disp.x=aabbox[0].x;
							player->SparkLow(disp, glm::vec3(0, -1, 0));
						
							return 1;
						}

						if (r == 1)
						{
						//	player->GetRootModel()->MoveY(-dy);
							player->GetRootModel()->RotateYaw(-da);
							player->GetRootModel()->RotatePitch(-da);
//							player->Spark(player->GetRootModel()->GetPosition(), glm::vec3(0,  1,  0));
							glm::vec3 disp = player->GetRootModel()->GetPosition();
							float px = player->GetRootModel()->GetPosition().x;
							if (px > aabbox[7].x) disp.x = aabbox[7].x;
							if (px < aabbox[0].x) disp.x = aabbox[0].x;
							player->SparkLow(disp, glm::vec3(0, 1, 0));
						
							return 1;
						}
						
					}
				}

				return 0;
			}

			// ----------------------------------------------------------

			bool IsFiring() const
			{
				return LaserState == 0;
			}
			
			vml::geo3d::collisions::EllipsoidCollider *GetFrontCollider()
			{
				return FrontCollider;
			}

			// ------------------------------------------------------------------------------------

			vml::geo3d::collisions::EllipsoidCollider *GetRearCollider()
			{
				return RearCollider;
			}

			// ------------------------------------------------------------------------------------

			vml::overlays::TexturedCylinder  *GetLaserFlash()
			{
				return LaserFlash;
			}

			// ------------------------------------------------------------------------------------
			
			void HitAnim(vml::models::Model3d *model, const glm::vec3& impactpoint)
			{
				if (HitAnimState == 0)
				{

					HitAnimCounter++;

					if (HitAnimCounter > HitAnimIterations)
					{
						HitAnimState = 1;
						HitAnimCounter = 0;
					}
				}

				if (HitAnimState == 1)
				{
					HitAnimCounter++;

					if (HitAnimCounter > HitAnimIterations)
					{
						HitAnimState = 0;
						HitAnimCounter = 0;

						vml::TexturedSparkEmitter->AddSphereEmitter(24, 0.5f, 10, 5, impactpoint, 2.0, model->GetRightVector(), 15);

					}
				}
			}
			
			// ---------------------------------------------------
			// ctor / dtor

			LaserCouple()
			{
				Object = nullptr;
				StartModel = nullptr;
				EndModel = nullptr;
				LaserFlash = nullptr;
				TurnOnPeriod = 1;
				TurnOffPeriod = 1;
				LaserTimePeriod = 0;
				Interdicted = false;
				LaserSize = 10;
				LaserState = 0;
				FrontCollider = nullptr;
				RearCollider = nullptr;
		
				// hit anim

				HitAnimState = false;
				HitAnimIterations = 100;
				HitAnimCounter = 0;

			}

			~LaserCouple()
			{
			}

	};

}
