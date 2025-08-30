#pragma once

namespace fa2040
{
	/////////////////////////////////////////////////////////
	// crushers

	class CrusherCouple
	{

		private:

			// models

			vml::objects::Object3d *Object;
			vml::models::Model3d   *StartModel;
			vml::models::Model3d   *EndModel;
			vml::models::Model3d   *StartPistonModel;
			vml::models::Model3d   *EndPistonModel;
			float					InitialPosY;
			std::clock_t		    ClockStart;

			// anim control

			bool									   HitAnimState;
			int										   HitAnimCounter;
			int										   HitAnimIterations;

		public:

			// -------------------------------------------------------------------

			int			State;
			bool		Interdicted;
			float		OnSpeed;
			float		OffSpeed;
			float		StopHeight;
			float		Scale;
			float		StopTimeIntervalOn;
			float		StopTimeIntervalOff;
			glm::vec3	UpDir;

			// -------------------------------------------------------------------
			// getters

			vml::objects::Object3d	   *Get3DObject()				const { return Object; }
			vml::models::Model3d	   *GetStartModel()				const { return StartModel; }
			vml::models::Model3d	   *GetStartPistonModel()		const { return StartPistonModel; }
			vml::models::Model3d	   *GetEndPistonModel()			const { return EndPistonModel; }
			vml::models::Model3d	   *GetEndModel()				const { return EndModel; }
			vml::models::Model3d	   *GetRootModel()				const { return Object->GetRootModel(); }

			// -------------------------------------------------------------------

			void CreateObject(const std::string &gameprojectdir, const std::string &screenname)
			{

				Object = new vml::objects::Object3d(screenname);

				int rendermode = vml::models::Model3d::RENDER_SOLID;
				int lighttype = vml::shaders::GlShaderProgram::PBR_POINT_LIGHT;

				//		rendermode = vml::models::Model3d::RENDER_WIRE;

				StartModel = Object->AddModel("start",
											  "fa2040\\crusher\\newcrusher.3df",
											  glm::vec3(0, 0, 0),
											  glm::vec3(0, 0, 0),
											  glm::vec3(1, 1, 1),
											  rendermode,
											  lighttype);

				StartPistonModel = Object->AddModel("startpiston",
													"fa2040\\crusher\\lowerpiston.3df",
													glm::vec3(0, 0, 0),
													glm::vec3(0, 0, 0),
													glm::vec3(1, 1, 1),
													rendermode,
													lighttype);

				float h = 50;

				EndModel = Object->AddModel("end",
											"fa2040\\crusher\\newcrusher.3df",
											glm::vec3(0, 0, -h),
											glm::vec3(180, 0, 0),
											glm::vec3(1, 1, 1),
											rendermode,
											lighttype);

				EndPistonModel = Object->AddModel("endpiston",
													"fa2040\\crusher\\upperpiston.3df",
													glm::vec3(0, 0, 0),
													glm::vec3(0, 0, 0),
													glm::vec3(1, 1, 1),
													rendermode,
													lighttype);

				// attach each object to each other

				Object->Link("start", "end");
				Object->Link("start", "startpiston");
				Object->Link("end", "endpiston");

				// finalize object

				Scale = 3;

				Object->Finalize(glm::vec3(0, 0, 0), glm::vec3(90, 0, 0), glm::vec3(1, 1, 1));
				Object->Scale(Scale);

				//Object->SetAABoundingBoxToTrue();

				vml::ObjectManager->Add(Object);

				StartPistonModel->UnlockPosition();
				EndPistonModel->UnlockPosition();

				glm::vec3 he = StartPistonModel->GetCurrentMesh()->GetBoundingBoxExtents();
				
				float dhy = 2.0*he.y;

				StartPistonModel->MoveZ(dhy);
				EndPistonModel->MoveZ(dhy);

				StopHeight = -5;
				
				UpDir = glm::vec3(0, 1, 0);

				// compute initial position

				const glm::vec3 *aabbox0 = StartPistonModel->GetAlignedBoundingBox();
				const glm::vec3 *aabbox1 = EndPistonModel->GetAlignedBoundingBox();
				glm::vec3 p = aabbox0[3]*Scale - glm::vec3(0, dhy, 0);
				glm::vec3 q = aabbox1[0]*Scale + glm::vec3(0, dhy, 0);
				glm::vec3 dc = q - p;
		
				InitialPosY = sqrtf(dc.x*dc.x + dc.y*dc.y + dc.z*dc.z);

			}

			// -------------------------------------------------------------------------------------

			void Controller4(vml::views::View *view, float deltatime)
			{
				
				const glm::vec3 *aabbox0 = StartPistonModel->GetAlignedBoundingBox();
				const glm::vec3 *aabbox1 = EndPistonModel->GetAlignedBoundingBox();

				glm::vec3 dc = aabbox1[0] - aabbox0[3];

		//		float l = dc.x*dc.x + dc.y*dc.y + dc.z*dc.z;
				
				float dp = UpDir.x*dc.x + UpDir.y*dc.y + UpDir.z*dc.z;

			//	vml::os::Trace("%f\n", dp);

			//	vml::DebugRender.DrawLine(aabbox0[3], aabbox1[0], vml::colors::Wheat, vml::colors::Wheat, view);

			//	aabbox0 = StartModel->GetAlignedBoundingBox();

			//	vml::DebugRender.DrawPoint(aabbox0[0], vml::colors::Red, view);		//min
			//	vml::DebugRender.DrawPoint(aabbox0[1], vml::colors::Green, view);
			//	vml::DebugRender.DrawPoint(aabbox0[2], vml::colors::Blue, view);
			//	vml::DebugRender.DrawPoint(aabbox0[3], vml::colors::Yellow, view);
			//	vml::DebugRender.DrawPoint(aabbox0[4], vml::colors::Red, view);
			//	vml::DebugRender.DrawPoint(aabbox0[5], vml::colors::Green, view);
			//	vml::DebugRender.DrawPoint(aabbox0[6], vml::colors::Blue, view);
			//	vml::DebugRender.DrawPoint(aabbox0[7], vml::colors::Yellow, view);	// max

			//	vml::os::Trace("%f %f %f : %f\n", dp.x, dp.y, dp.z);
				
				if (State == 0)
				{
				//	vml::os::Trace("%d %f %f\n", State, dp,StopHeight);

					if ( dp > StopHeight)
					{
						StartPistonModel->MoveZ(-OnSpeed * deltatime);
						EndPistonModel->MoveZ(-OnSpeed * deltatime);
					}
					else
					{
						State = 1;
						ClockStart = std::clock();
					}
				}
				
				if (State == 1)
				{
			//		vml::os::Trace("%d\n", State);

					if ((std::clock() - ClockStart) / (double)CLOCKS_PER_SEC > StopTimeIntervalOn)
					{
						State = 2;
					}
				}

				if (State == 2)
				{
					//		vml::os::Trace("%d %f\n", State,l);

					if ( dp < InitialPosY )
					{
						StartPistonModel->MoveZ(OffSpeed * deltatime);
						EndPistonModel->MoveZ(OffSpeed * deltatime);
					}
					else
					{
						State = 3;
						ClockStart = std::clock();
					}
				}

				if (State == 3)
				{
					//		vml::os::Trace("%d\n", State);

					if ((std::clock() - ClockStart) / (double)CLOCKS_PER_SEC > StopTimeIntervalOff)
					{
						State = 0;
					}
				}
				
			//	vml::DebugRender.DrawAABBox(StartPistonModel->GetOrientedBoundingBox()[0], StartPistonModel->GetOrientedBoundingBox()[6], vml::colors::Red, view);
			//	vml::DebugRender.DrawAABBox(EndPistonModel->GetOrientedBoundingBox()[0], EndPistonModel->GetOrientedBoundingBox()[6], vml::colors::Red, view);
				
			}

			// ----------------------------------------------------------
		
			void ProcessCollision(vml::views::View *view, fa2040::CleoCopter *player)
			{

				float r0, r1,rd,l;
				glm::vec3 d;

				r1 = player->Get3DObject()->GetRadius();
				r0 = Object->GetRadius();

				d = Object->GetBoundingBoxCenter() - player->Get3DObject()->GetPosition();

				rd = r0 + r1;

				if (d.x*d.x + d.y*d.y + d.z*d.z > rd*rd)
					return;

				//vml::DebugRender.DrawSphere(Object->GetBoundingBoxCenter(), r0*2,vml::colors::Red, view);
				//vml::DebugRender.DrawAABBox(StartModel->GetOrientedBoundingBox()[0], StartModel->GetOrientedBoundingBox()[6], vml::colors::Red, view);
				//vml::DebugRender.DrawAABBox(EndModel->GetOrientedBoundingBox()[0], EndModel->GetOrientedBoundingBox()[6], vml::colors::Red, view);
				//vml::DebugRender.DrawAABBox(StartPistonModel->GetOrientedBoundingBox()[0], StartPistonModel->GetOrientedBoundingBox()[6], vml::colors::Red, view);
				//vml::DebugRender.DrawAABBox(EndPistonModel->GetOrientedBoundingBox()[0], EndPistonModel->GetOrientedBoundingBox()[6], vml::colors::Red, view);

				// collision between starting crusher

				r0 = StartModel->GetRadius();

				d = StartModel->GetTransformedPosition() - player->Get3DObject()->GetPosition();

				// squared distance comparison

				l = d.x*d.x + d.y*d.y + d.z*d.z;

				rd = r0 + r1;

				if (l < rd * rd)
				{
				
					//	vml::DebugRender.DrawSphere(StartModel, vml::colors::Red, view);
					//	vml::DebugRender.DrawAABBox(StartModel->GetOrientedBoundingBox()[0], StartModel->GetOrientedBoundingBox()[6], vml::colors::Red, view);
					
					const glm::vec3 *aobbox = StartModel->GetOrientedBoundingBox();

					vml::geo3d::collisions::MTV &mtv = player->Mtv;

					if (vml::geo3d::collisions::AOBBoxVsEllipsoid(view,
																aobbox[0],
																aobbox[1],
																aobbox[2],
																aobbox[3],
																aobbox[4],
																aobbox[5],
																aobbox[6],
																aobbox[7],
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

						Velocity = mtv.SurfaceNormal *  glm::length(Velocity) * player->Get3DObject()->GetRestitutionFactor()*1.1f;
						Velocity.z = 0.0f;

						// resolve bump animation using normal direction

						// if you want to bump if a velocity is over a trheshold, comment out this

						//	if (Velocity.x*Velocity.x + Velocity.y*Velocity.y + Velocity.z*Velocity.z > 500)
						{
							if (mtv.SurfaceNormal.x < 0) player->SetBumpFlag(fa2040::CleoCopter::BUMP_RIGHT);
							if (mtv.SurfaceNormal.x > 0) player->SetBumpFlag(fa2040::CleoCopter::BUMP_LEFT);
							if (mtv.SurfaceNormal.y > 0) player->SetBumpFlag(fa2040::CleoCopter::BUMP_UP);
							if (mtv.SurfaceNormal.y < 0) player->SetBumpFlag(fa2040::CleoCopter::BUMP_DOWN);

							// exit as soon as we have a bump

							return;
						}
					}
				}

				// collision between end crusher

				r0 = EndModel->GetRadius();

				d = EndModel->GetTransformedPosition() - player->Get3DObject()->GetPosition();

				// squared distance comparison

				l = d.x*d.x + d.y*d.y + d.z*d.z;

				rd = r0 + r1;

				if (l < rd * rd)
				{

				//	vml::DebugRender.DrawSphere(EndModel, vml::colors::Red, view);
				//	vml::DebugRender.DrawAABBox(EndModel->GetOrientedBoundingBox()[0], EndModel->GetOrientedBoundingBox()[6], vml::colors::Red, view);
				
					const glm::vec3 *aobbox = EndModel->GetOrientedBoundingBox();

					vml::geo3d::collisions::MTV &mtv = player->Mtv;

					if (vml::geo3d::collisions::AOBBoxVsEllipsoid(view,
																  aobbox[0],
																  aobbox[1],
																  aobbox[2],
																  aobbox[3],
																  aobbox[4],
																  aobbox[5],
																  aobbox[6],
																  aobbox[7],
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

						Velocity = mtv.SurfaceNormal *  glm::length(Velocity) * player->Get3DObject()->GetRestitutionFactor()*1.1f;
						Velocity.z = 0.0f;

						// resolve bump animation using normal direction

						// if you want to bump if a velocity is over a trheshold, comment out this

						//	if (Velocity.x*Velocity.x + Velocity.y*Velocity.y + Velocity.z*Velocity.z > 500)
						{
							if (mtv.SurfaceNormal.x < 0) player->SetBumpFlag(fa2040::CleoCopter::BUMP_RIGHT);
							if (mtv.SurfaceNormal.x > 0) player->SetBumpFlag(fa2040::CleoCopter::BUMP_LEFT);
							if (mtv.SurfaceNormal.y > 0) player->SetBumpFlag(fa2040::CleoCopter::BUMP_UP);
							if (mtv.SurfaceNormal.y < 0) player->SetBumpFlag(fa2040::CleoCopter::BUMP_DOWN);

							// exit as soon as we have a bump

							return;
						}
					}
				}

				// start piston collision

				r0 = StartPistonModel->GetRadius();

				d = StartPistonModel->GetTransformedPosition() - player->Get3DObject()->GetPosition();

				// squared distance comparison

				l = d.x*d.x + d.y*d.y + d.z*d.z;

				rd = r0 + r1;

				if (l < rd * rd)
				{

				//	vml::DebugRender.DrawSphere(StartPistonModel, vml::colors::Red, view);
				//	vml::DebugRender.DrawAABBox(StartPistonModel->GetOrientedBoundingBox()[0], StartPistonModel->GetOrientedBoundingBox()[6], vml::colors::Red, view);
			
					const glm::vec3 *aobbox = StartPistonModel->GetOrientedBoundingBox();

					vml::geo3d::collisions::MTV &mtv = player->Mtv;

					if (vml::geo3d::collisions::AOBBoxVsEllipsoid(view,
																  aobbox[0],
																  aobbox[1],
																  aobbox[2],
																  aobbox[3],
																  aobbox[4],
																  aobbox[5],
																  aobbox[6],
																  aobbox[7],
																  player->GetFrontCollider()->GetPosition(),
																  player->GetFrontCollider()->GetRightVector(),
																  player->GetFrontCollider()->GetUpVector(),
																  player->GetFrontCollider()->GetForwardVector(),
																  player->GetFrontCollider()->GetRadii(),
																  mtv))

					{
				
					//	vml::DebugRender.DrawSphere(StartPistonModel, vml::colors::Red, view);
					//	vml::DebugRender.DrawAABBox(StartPistonModel->GetOrientedBoundingBox()[0], StartPistonModel->GetOrientedBoundingBox()[6], vml::colors::Red, view);

						//  restrict movement to xy plane

						player->Get3DObject()->Move(glm::vec3(mtv.Distance*mtv.Normal.x, mtv.Distance*mtv.Normal.y, 0));

						glm::vec3 &Velocity = player->Get3DObject()->GetVelocity();

						// velocity is bound to xy plane

						Velocity = mtv.SurfaceNormal *  glm::length(Velocity) * player->Get3DObject()->GetRestitutionFactor()*1.1f;
						Velocity.z = 0.0f;

						// resolve bump animation using normal direction

						// if you want to bump if a velocity is over a trheshold, comment out this

						//	if (Velocity.x*Velocity.x + Velocity.y*Velocity.y + Velocity.z*Velocity.z > 500)
						{
							if (mtv.SurfaceNormal.x < 0) player->SetBumpFlag(fa2040::CleoCopter::BUMP_RIGHT);
							if (mtv.SurfaceNormal.x > 0) player->SetBumpFlag(fa2040::CleoCopter::BUMP_LEFT);
							if (mtv.SurfaceNormal.y > 0) player->SetBumpFlag(fa2040::CleoCopter::BUMP_UP);
							if (mtv.SurfaceNormal.y < 0) player->SetBumpFlag(fa2040::CleoCopter::BUMP_DOWN);

							// exit as soon as we have a bump

							return;
						}

					}
				}

				// start piston collision

				r0 = EndPistonModel->GetRadius();

				d = EndPistonModel->GetTransformedPosition() - player->Get3DObject()->GetPosition();

				// squared distance comparison

				l = d.x*d.x + d.y*d.y + d.z*d.z;

				rd = r0 + r1;

				if (l < rd * rd)
				{

				//	vml::DebugRender.DrawSphere(EndPistonModel, vml::colors::Red, view);
				//	vml::DebugRender.DrawAABBox(EndPistonModel->GetOrientedBoundingBox()[0], EndPistonModel->GetOrientedBoundingBox()[6], vml::colors::Red, view);

					const glm::vec3 *aobbox = EndPistonModel->GetOrientedBoundingBox();

					vml::geo3d::collisions::MTV &mtv = player->Mtv;

					if (vml::geo3d::collisions::AOBBoxVsEllipsoid(view,
																  aobbox[0],
																  aobbox[1],
																  aobbox[2],
																  aobbox[3],
																  aobbox[4],
																  aobbox[5],
																  aobbox[6],
																  aobbox[7],
																  player->GetFrontCollider()->GetPosition(),
																  player->GetFrontCollider()->GetRightVector(),
																  player->GetFrontCollider()->GetUpVector(),
																  player->GetFrontCollider()->GetForwardVector(),
																  player->GetFrontCollider()->GetRadii(),
																  mtv))

					{

						//	vml::DebugRender.DrawSphere(StartPistonModel, vml::colors::Red, view);
						//	vml::DebugRender.DrawAABBox(StartPistonModel->GetOrientedBoundingBox()[0], StartPistonModel->GetOrientedBoundingBox()[6], vml::colors::Red, view);

						//  restrict movement to xy plane

						player->Get3DObject()->Move(glm::vec3(mtv.Distance*mtv.Normal.x, mtv.Distance*mtv.Normal.y, 0));

						glm::vec3 &Velocity = player->Get3DObject()->GetVelocity();

						// velocity is bound to xy plane

						Velocity = mtv.SurfaceNormal *  glm::length(Velocity) * player->Get3DObject()->GetRestitutionFactor()*1.1f;
						Velocity.z = 0.0f;

						// resolve bump animation using normal direction

						// if you want to bump if a velocity is over a trheshold, comment out this

						//	if (Velocity.x*Velocity.x + Velocity.y*Velocity.y + Velocity.z*Velocity.z > 500)
						{
							if (mtv.SurfaceNormal.x < 0) player->SetBumpFlag(fa2040::CleoCopter::BUMP_RIGHT);
							if (mtv.SurfaceNormal.x > 0) player->SetBumpFlag(fa2040::CleoCopter::BUMP_LEFT);
							if (mtv.SurfaceNormal.y > 0) player->SetBumpFlag(fa2040::CleoCopter::BUMP_UP);
							if (mtv.SurfaceNormal.y < 0) player->SetBumpFlag(fa2040::CleoCopter::BUMP_DOWN);

							// exit as soon as we have a bump

							return;
						}

					}

				}

			}

			// ------------------------------------------------------------------------------------

			void HitAnim(vml::models::Model3d *model, const glm::vec3& impactpoint)
			{
				
				if (HitAnimState == 0)
				{

					//	vml::os::Trace("%f\n", angle);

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

			CrusherCouple()
			{

				Object = nullptr;
				StartModel = nullptr;
				EndModel = nullptr;
				StartPistonModel = nullptr;
				EndPistonModel = nullptr;

				Interdicted = false;
				State = 0;

				// hit anim
				
				HitAnimState = false;
				HitAnimIterations = 100;
				HitAnimCounter = 0;

				OnSpeed = 16 * 16 *0.05f;
				OffSpeed = 16 *16 *0.05f;
				StopHeight = 0;
				StopTimeIntervalOn = 3;
				StopTimeIntervalOff = 1;
				InitialPosY = 0;
			}

			~CrusherCouple()
			{
			}

	};

}
