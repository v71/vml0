#pragma once

namespace fa2040
{

	class Tank
	{

		private:

			// linear control
			
			bool									   HitAnimState;
			int										   HitAnimCounter;
			int										   HitAnimIterations;
			
			// firing

			float									   BulletCutOffDist;
			glm::vec3								   NearestHitPoint;
		
			// sparks

			float									   SparkSize;
			float									   SparkPoints;
			float									   SparkSpeed;
			float									   SparkSpeedDeviation;
			float									   SparkLifeSpan;
			float									   Elongazion;

			// patrolling

			int										   PathState;
			float									   Speed;
			float									   Velocity;
			float									   RightLimit;
			float									   LeftLimit;
			float									   PathT;
			float									   PathDir;
			float								       GiveUpDistance;

			// models

			vml::objects::Object3d					  *Object;
			vml::models::Model3d					  *RootModel;
			vml::models::Model3d					  *LeftTrackModel;
			vml::models::Model3d					  *RightTrackModel;
			vml::models::Model3d					  *TurretModel;
			vml::models::Model3d					  *LeftMissileModel;
			vml::models::Model3d					  *RightMissileModel;
			vml::models::Model3d					  *FrontRightTyreModel;
			vml::models::Model3d					  *FrontLeftTyreModel;
			vml::models::Model3d					  *RearRightTyreModel;
			vml::models::Model3d					  *RearLeftTyreModel;

			// colliders

			vml::geo3d::collisions::EllipsoidCollider *FrontCollider;
			vml::geo3d::collisions::ApproximatedEllipsoid ApproxFrontCollider;

			// overlays

			vml::overlays::TexturedQuadFan  *GunMuzzleFlash0;
			vml::overlays::TexturedQuadFan  *GunMuzzleFlash1;
			vml::overlays::TexturedQuadFan  *Bullet1;
			vml::overlays::TexturedQuadFan  *Bullet2;
			vml::overlays::TexturedQuadFan  *Bullet3;
			vml::overlays::TexturedQuadFan  *Bullet4;
			vml::overlays::TexturedQuadFan  *Bullet5;
			vml::overlays::TexturedQuadFan  *Bullet6;
			vml::overlays::TexturedQuadFan  *Bullet7;
			vml::overlays::TexturedQuadFan  *Bullet8;
			vml::overlays::TexturedQuadFan  *Bullet9;
			vml::overlays::TexturedQuadFan  *Bullet10;
			vml::overlays::TexturedQuadFan  *Bullet11;
			vml::overlays::TexturedQuadFan  *Bullet12;
			vml::overlays::TexturedQuadFan  *Bullet13;
			vml::overlays::TexturedQuadFan  *Bullet14;

		public:

			// -------------------------------------------------------------------
			// Controller

			void Controller4(vml::views::View *view, float deltatime)
			{

				//  fire control

				if (FirePressed)
				{

					//					float speed = 0.4f;
					float speed = 0.3f;

					GunMuzzleFlash0->Rotation += glm::vec3(1, 0, 0);
					GunMuzzleFlash0->Visible = true;
					GunMuzzleFlash1->Rotation += glm::vec3(1, 0, 0);
					GunMuzzleFlash1->Visible = true;

					Bullet1->Visible = 1;
					Bullet1->Position -= glm::vec3(speed, 0, 0);
					if (Bullet1->Position.x < BulletCutOffDist) Bullet1->Position = glm::vec3(-9, 0.0f, 0);

					Bullet2->Visible = 1;
					Bullet2->Position -= glm::vec3(speed, 0, 0);
					if (Bullet2->Position.x < BulletCutOffDist) Bullet2->Position = glm::vec3(-9, 0.0f, 0);

					Bullet3->Visible = 1;
					Bullet3->Position -= glm::vec3(speed, 0, 0);
					if (Bullet3->Position.x < BulletCutOffDist) Bullet3->Position = glm::vec3(-9, 0.0f, 0);

					Bullet4->Visible = 1;
					Bullet4->Position -= glm::vec3(speed, 0, 0);
					if (Bullet4->Position.x < BulletCutOffDist) Bullet4->Position = glm::vec3(-9, 0.0f, 0);

					Bullet5->Visible = 1;
					Bullet5->Position -= glm::vec3(speed, 0, 0);
					if (Bullet5->Position.x < BulletCutOffDist) Bullet5->Position = glm::vec3(-9, 0.0f, 0);

					Bullet6->Visible = 1;
					Bullet6->Position -= glm::vec3(speed, 0, 0);
					if (Bullet6->Position.x < BulletCutOffDist) Bullet6->Position = glm::vec3(-9, 0.0f, 0);

					Bullet7->Visible = 1;
					Bullet7->Position -= glm::vec3(speed, 0, 0);
					if (Bullet7->Position.x < BulletCutOffDist) Bullet7->Position = glm::vec3(-9, 0.0f, 0);

					//
					Bullet8->Visible = 1;
					Bullet8->Position -= glm::vec3(speed, 0, 0);
					if (Bullet8->Position.x < BulletCutOffDist) Bullet8->Position = glm::vec3(-9, 0.0f, 0);

					Bullet9->Visible = 1;
					Bullet9->Position -= glm::vec3(speed, 0, 0);
					if (Bullet9->Position.x < BulletCutOffDist) Bullet9->Position = glm::vec3(-9, 0.0f, 0);

					Bullet10->Visible = 1;
					Bullet10->Position -= glm::vec3(speed, 0, 0);
					if (Bullet10->Position.x < BulletCutOffDist) Bullet10->Position = glm::vec3(-9, 0.0f, 0);

					Bullet11->Visible = 1;
					Bullet11->Position -= glm::vec3(speed, 0, 0);
					if (Bullet11->Position.x < BulletCutOffDist) Bullet11->Position = glm::vec3(-9, 0.0f, 0);

					Bullet12->Visible = 1;
					Bullet12->Position -= glm::vec3(speed, 0, 0);
					if (Bullet12->Position.x < BulletCutOffDist) Bullet12->Position = glm::vec3(-9, 0.0f, 0);

					Bullet13->Visible = 1;
					Bullet13->Position -= glm::vec3(speed, 0, 0);
					if (Bullet13->Position.x < BulletCutOffDist) Bullet13->Position = glm::vec3(-9, 0.0f, 0);

					Bullet14->Visible = 1;
					Bullet14->Position -= glm::vec3(speed, 0, 0);
					if (Bullet14->Position.x < BulletCutOffDist) Bullet14->Position = glm::vec3(-9, 0.0f, 0);

					if (PlayerHit)
					{
					
					//	vml::os::Trace("player hit\n");

						glm::vec3 bulletpos;
						float dp;
					
						glm::vec3 gunpos = LeftMissileModel->GetTransformedPosition();
						glm::vec3 gundir = LeftMissileModel->GetRightVector();

						bulletpos = Bullet1->GetTransformedPosition() - NearestHitPoint;
						dp = (gundir.x*bulletpos.x + gundir.y*bulletpos.y + gundir.z*bulletpos.z) / glm::length(bulletpos);
						if (dp < 0) Bullet1->Visible = 0;

						bulletpos = Bullet2->GetTransformedPosition() - NearestHitPoint;
						dp = (gundir.x*bulletpos.x + gundir.y*bulletpos.y + gundir.z*bulletpos.z) / glm::length(bulletpos);
						if (dp < 0) Bullet2->Visible = 0;

						bulletpos = Bullet3->GetTransformedPosition() - NearestHitPoint;
						dp = (gundir.x*bulletpos.x + gundir.y*bulletpos.y + gundir.z*bulletpos.z) / glm::length(bulletpos);
						if (dp < 0) Bullet3->Visible = 0;

						bulletpos = Bullet4->GetTransformedPosition() - NearestHitPoint;
						dp = (gundir.x*bulletpos.x + gundir.y*bulletpos.y + gundir.z*bulletpos.z) / glm::length(bulletpos);
						if (dp < 0) Bullet4->Visible = 0;

						bulletpos = Bullet5->GetTransformedPosition() - NearestHitPoint;
						dp = (gundir.x*bulletpos.x + gundir.y*bulletpos.y + gundir.z*bulletpos.z) / glm::length(bulletpos);
						if (dp < 0) Bullet5->Visible = 0;

						bulletpos = Bullet6->GetTransformedPosition() - NearestHitPoint;
						dp = (gundir.x*bulletpos.x + gundir.y*bulletpos.y + gundir.z*bulletpos.z) / glm::length(bulletpos);
						if (dp < 0) Bullet6->Visible = 0;

						bulletpos = Bullet7->GetTransformedPosition() - NearestHitPoint;
						dp = (gundir.x*bulletpos.x + gundir.y*bulletpos.y + gundir.z*bulletpos.z) / glm::length(bulletpos);
						if (dp < 0) Bullet7->Visible = 0;
				
						bulletpos = Bullet8->GetTransformedPosition() - NearestHitPoint;
						dp = (gundir.x*bulletpos.x + gundir.y*bulletpos.y + gundir.z*bulletpos.z) / glm::length(bulletpos);
						if (dp < 0) Bullet8->Visible = 0;

						bulletpos = Bullet9->GetTransformedPosition() - NearestHitPoint;
						dp = (gundir.x*bulletpos.x + gundir.y*bulletpos.y + gundir.z*bulletpos.z) / glm::length(bulletpos);
						if (dp < 0) Bullet9->Visible = 0;

						bulletpos = Bullet10->GetTransformedPosition() - NearestHitPoint;
						dp = (gundir.x*bulletpos.x + gundir.y*bulletpos.y + gundir.z*bulletpos.z) / glm::length(bulletpos);
						if (dp < 0) Bullet10->Visible = 0;

						bulletpos = Bullet11->GetTransformedPosition() - NearestHitPoint;
						dp = (gundir.x*bulletpos.x + gundir.y*bulletpos.y + gundir.z*bulletpos.z) / glm::length(bulletpos);
						if (dp < 0) Bullet11->Visible = 0;

						bulletpos = Bullet12->GetTransformedPosition() - NearestHitPoint;
						dp = (gundir.x*bulletpos.x + gundir.y*bulletpos.y + gundir.z*bulletpos.z) / glm::length(bulletpos);
						if (dp < 0) Bullet12->Visible = 0;

						bulletpos = Bullet13->GetTransformedPosition() - NearestHitPoint;
						dp = (gundir.x*bulletpos.x + gundir.y*bulletpos.y + gundir.z*bulletpos.z) / glm::length(bulletpos);
						if (dp < 0) Bullet13->Visible = 0;

						bulletpos = Bullet14->GetTransformedPosition() - NearestHitPoint;
						dp = (gundir.x*bulletpos.x + gundir.y*bulletpos.y + gundir.z*bulletpos.z) / glm::length(bulletpos);
						if (dp < 0) Bullet14->Visible = 0;
					
					}
				
				}
				else
				{

					GunMuzzleFlash0->Visible = 0;
					GunMuzzleFlash1->Visible = 0;
					Bullet1->Visible = 0;
					Bullet2->Visible = 0;
					Bullet3->Visible = 0;
					Bullet4->Visible = 0;
					Bullet5->Visible = 0;
					Bullet6->Visible = 0;
					Bullet7->Visible = 0;
					Bullet8->Visible = 0;
					Bullet9->Visible = 0;
					Bullet10->Visible = 0;
					Bullet11->Visible = 0;
					Bullet12->Visible = 0;
					Bullet13->Visible = 0;
					Bullet14->Visible = 0;

				}

			}

		public:

			// finite machine state

			bool		   FirePressed;
			bool		   PlayerHit;

			// -------------------------------------------------------------------
			// getters

			vml::objects::Object3d					  *Get3DObject()			const { return Object; }
			vml::models::Model3d					  *GetRootModel()			const { return RootModel; }
			vml::models::Model3d					  *GetLeftTrackModel()		const { return LeftTrackModel; }
			vml::models::Model3d					  *GetRightTrackModel()		const { return RightTrackModel; }
			vml::models::Model3d					  *GetTurretModel()			const { return TurretModel; }
			vml::models::Model3d					  *GetLeftMissileModel()	const { return LeftMissileModel; }
			vml::models::Model3d					  *GetRightMissileModel()	const { return RightMissileModel; }
			vml::models::Model3d					  *GetFrontRightTyreModel()	const { return FrontRightTyreModel; }
			vml::models::Model3d					  *GetFrontLeftTyreModel()	const { return FrontLeftTyreModel; }
			vml::models::Model3d					  *GetRearRightTyreModel()	const { return RearRightTyreModel; }
			vml::models::Model3d					  *GetRearLeftTyreModel()	const { return RearLeftTyreModel; }

			// colliders

			vml::geo3d::collisions::EllipsoidCollider *GetFrontCollider()		const { return FrontCollider; }
		
			float									   GetSpeed()				const { return Speed; }
			bool									   IsMoving()				const { return PathState != 0; }

			// -------------------------------------------------------------------

			void CreateObject(const std::string &gameprojectdir, const std::string &screenname)
			{

				Object = new vml::objects::Object3d(screenname);

				int rendermode = vml::models::Model3d::RENDER_SOLID;
				int lighttype = vml::shaders::GlShaderProgram::PBR_POINT_LIGHT;

				float f = 0.25f;

				//		rendermode = vml::models::Model3d::RENDER_WIRE;

				RootModel = Object->AddModel("body",
											 "fa2040\\tank0\\body.3df",
											 glm::vec3(0, 0, 0),
											 glm::vec3(0, 0, 0),
											 glm::vec3(1, 1, 1),
											 rendermode,
											 lighttype);

				LeftTrackModel = Object->AddModel("lefttrack",
												  "fa2040\\tank0\\lefttrack1.3df",
												  glm::vec3(0, -5 / f, 10 / f),
												  glm::vec3(0, 0, 0),
												  glm::vec3(1, 1, 1),
												  rendermode,
												  lighttype);

				RightTrackModel = Object->AddModel("righttrack",
												   "fa2040\\tank0\\righttrack1.3df",
												   glm::vec3(0, -5 / f, -10 / f),
												   glm::vec3(0, 0, 0),
												   glm::vec3(1, 1, 1),
												   rendermode,
												   lighttype);


				TurretModel = Object->AddModel("turret",
												"fa2040\\tank0\\turret.3df",
												glm::vec3(0, 13 / f, 0),
												glm::vec3(0, 0, 0),
												glm::vec3(1, 1, 1),
												rendermode,
												lighttype);

				LeftMissileModel = Object->AddModel("leftmissile",
													"fa2040\\tank0\\leftmissile.3df",
													glm::vec3(0, -3 / f, 9 / f),
													glm::vec3(0, 0, 0),
													glm::vec3(1, 1, 1),
													rendermode,
													lighttype);

				RightMissileModel = Object->AddModel("rightmissile",
													 "fa2040\\tank0\\rightmissile.3df",
													 glm::vec3(0, -3 / f, -9 / f),
													 glm::vec3(0, 0, 0),
													 glm::vec3(1, 1, 1),
													 rendermode,
													 lighttype);

				FrontRightTyreModel = Object->AddModel("frontrighttyre",
													   "fa2040\\tank0\\tyre.3df",
													   glm::vec3(-15.5 / f, -0.75 / f, -0.33 / f),
													   glm::vec3(0, 0, 0),
													   glm::vec3(1, 1, 1),
													   rendermode,
													   lighttype);

				RearRightTyreModel = Object->AddModel("rearighttyre",
													  "fa2040\\tank0\\tyre.3df",
													  glm::vec3(15.5 / f, -0.75 / f, -0.33 / f),
													  glm::vec3(0, 0, 0),
													  glm::vec3(1, 1, 1),
													  rendermode,
													  lighttype);

				FrontLeftTyreModel = Object->AddModel("frontlefttyre",
													  "fa2040\\tank0\\tyre.3df",
													  glm::vec3(-15.5 / f, -0.75 / f, 0.33 / f),
													  glm::vec3(0, 0, 0),
													  glm::vec3(1, 1, 1),
													  rendermode,
													  lighttype);

				RearLeftTyreModel = Object->AddModel("rearlefttyre",
													 "fa2040\\tank0\\tyre.3df",
													 glm::vec3(15.5 / f, -0.75 / f, 0.33 / f),
													 glm::vec3(0, 0, 0),
													 glm::vec3(1, 1, 1),
													 rendermode,
													 lighttype);

				// attach each object to each other

				Object->Link("body", "lefttrack");
				Object->Link("body", "righttrack");
				Object->Link("body", "turret");
				Object->Link("turret", "leftmissile");
				Object->Link("turret", "rightmissile");
				Object->Link("righttrack", "frontrighttyre");
				Object->Link("righttrack", "rearighttyre");
				Object->Link("lefttrack", "frontlefttyre");
				Object->Link("lefttrack", "rearlefttyre");

				// finalize object

				Object->Finalize(glm::vec3(0, 0, 0), glm::vec3(0, 0, 0), glm::vec3(1, 1, 1));
				Object->Scale(f*1.2f);
				//				Object->SetAABoundingBoxToTrue();

				vml::ObjectManager->Add(Object);

				RightMissileModel->UnlockAngles();
				LeftMissileModel->UnlockAngles();
				TurretModel->UnlockAngles();
				FrontRightTyreModel->UnlockAngles();
				RearRightTyreModel->UnlockAngles();
				FrontLeftTyreModel->UnlockAngles();
				RearLeftTyreModel->UnlockAngles();

				//  add colliders

				FrontCollider = Object->AddEllipsoidCollider(RootModel, glm::vec3(0, 0, 0), glm::vec3(40, 50, 40));

				// add overlays

				GunMuzzleFlash0 = new vml::overlays::TexturedQuadFan();
				GunMuzzleFlash0->Create(2, "tank\\MuzzleFlashOverlay0", "fa2040\\cleocopter\\muzzleflash2.png");
				GunMuzzleFlash0->AttachModel(LeftMissileModel);
				GunMuzzleFlash0->Scaling = glm::vec3(16 * 1.5f, 16, 16);
				GunMuzzleFlash0->Position = glm::vec3(-17.8f, 0.1f, 0.0f),
				GunMuzzleFlash0->Rotation = glm::vec3(0, 0, 0);
				GunMuzzleFlash0->Visible = 0;

				// add it to overlays manager

				vml::OverlaysManager->Add(GunMuzzleFlash0);

				// add overlays

				GunMuzzleFlash1 = new vml::overlays::TexturedQuadFan();
				GunMuzzleFlash1->Create(2, "tank\\MuzzleFlashOverlay1", "fa2040\\cleocopter\\muzzleflash2.png");
				GunMuzzleFlash1->AttachModel(RightMissileModel);
				GunMuzzleFlash1->Scaling = glm::vec3(16 * 1.5f, 16, 16);
				GunMuzzleFlash1->Position = glm::vec3(-17.8f, 0.1f, 0.0f),
				GunMuzzleFlash1->Rotation = glm::vec3(0, 0, 0);
				GunMuzzleFlash1->Visible = 0;

				// add it to overlays manager

				vml::OverlaysManager->Add(GunMuzzleFlash1);

				// bullet

				float pos = -9.0f;
				float dist = 23.0f;
				float mscale = 2.0f;

				Bullet1 = new vml::overlays::TexturedQuadFan();
				Bullet1->Create(2, "tank\\bullet1", "fa2040\\cleocopter\\bullet1.png");
				Bullet1->AttachModel(LeftMissileModel);
				Bullet1->Scaling = glm::vec3(10, 6, 3)*mscale;
				Bullet1->Position = glm::vec3(pos, 0.0f, 0.0f);
				Bullet1->Rotation = glm::vec3(0, 0, 0);
				Bullet1->Visible = 1;

				// add it to overlays manager

				vml::OverlaysManager->Add(Bullet1);

				// bullet

				Bullet2 = new vml::overlays::TexturedQuadFan();
				Bullet2->Create(2, "tank\\bullet2", "fa2040\\cleocopter\\bullet1.png");
				Bullet2->AttachModel(LeftMissileModel);
				Bullet2->Scaling = glm::vec3(10, 6, 3)*mscale;
				Bullet2->Position = glm::vec3(pos - dist, 0.0f, 0.0f);
				Bullet2->Rotation = glm::vec3(0, 0, 0);
				Bullet2->Visible = 1;

				// add it to overlays manager

				vml::OverlaysManager->Add(Bullet2);

				// bullet

				Bullet3 = new vml::overlays::TexturedQuadFan();
				Bullet3->Create(2, "tank\\bullet3", "fa2040\\cleocopter\\bullet1.png");
				Bullet3->AttachModel(LeftMissileModel);
				Bullet3->Scaling = glm::vec3(10, 6, 3)*mscale;
				Bullet3->Position = glm::vec3(pos - dist * 2, 0.0f, 0.0f);
				Bullet3->Rotation = glm::vec3(0, 0, 0);
				Bullet3->Visible = 1;

				// add it to overlays manager

				vml::OverlaysManager->Add(Bullet3);

				// bullet

				Bullet4 = new vml::overlays::TexturedQuadFan();
				Bullet4->Create(2, "tank\\bullet4", "fa2040\\cleocopter\\bullet1.png");
				Bullet4->AttachModel(LeftMissileModel);
				Bullet4->Scaling = glm::vec3(10, 6, 3)*mscale;
				Bullet4->Position = glm::vec3(pos - dist * 3, 0.0f, 0.0f);
				Bullet4->Rotation = glm::vec3(0, 0, 0);
				Bullet4->Visible = 1;

				// add it to overlays manager

				vml::OverlaysManager->Add(Bullet4);

				// bullet

				Bullet5 = new vml::overlays::TexturedQuadFan();
				Bullet5->Create(2, "tank\\bullet5", "fa2040\\cleocopter\\bullet1.png");
				Bullet5->AttachModel(LeftMissileModel);
				Bullet5->Scaling = glm::vec3(10, 6, 3)*mscale;
				Bullet5->Position = glm::vec3(pos - dist * 4, 0.0f, 0.0f);
				Bullet5->Rotation = glm::vec3(0, 0, 0);
				Bullet5->Visible = 1;

				// add it to overlays manager

				vml::OverlaysManager->Add(Bullet5);

				// bullet

				Bullet6 = new vml::overlays::TexturedQuadFan();
				Bullet6->Create(2, "tank\\bullet6", "fa2040\\cleocopter\\bullet1.png");
				Bullet6->AttachModel(LeftMissileModel);
				Bullet6->Scaling = glm::vec3(10, 6, 3)*mscale;
				Bullet6->Position = glm::vec3(pos - dist * 5, 0.0f, 0.0f);
				Bullet6->Rotation = glm::vec3(0, 0, 0);
				Bullet6->Visible = 1;

				// add it to overlays manager

				vml::OverlaysManager->Add(Bullet6);

				// bullet

				Bullet7 = new vml::overlays::TexturedQuadFan();
				Bullet7->Create(2, "tank\\bullet7", "fa2040\\cleocopter\\bullet1.png");
				Bullet7->AttachModel(LeftMissileModel);
				Bullet7->Scaling = glm::vec3(10, 6, 3)*mscale;
				Bullet7->Position = glm::vec3(pos - dist * 6, 0.0f, 0.0f);
				Bullet7->Rotation = glm::vec3(0, 0, 0);
				Bullet7->Visible = 1;

				// add it to overlays manager

				vml::OverlaysManager->Add(Bullet7);

				// bullet

				Bullet8 = new vml::overlays::TexturedQuadFan();
				Bullet8->Create(2, "tank\\bullet8", "fa2040\\cleocopter\\bullet1.png");
				Bullet8->AttachModel(RightMissileModel);
				Bullet8->Scaling = glm::vec3(10, 6, 3)*mscale;
				Bullet8->Position = glm::vec3(pos, 0.0f, 0.0f);
				Bullet8->Rotation = glm::vec3(0, 0, 0);
				Bullet8->Visible = 1;

				// add it to overlays manager

				vml::OverlaysManager->Add(Bullet8);

				// bullet

				Bullet9 = new vml::overlays::TexturedQuadFan();
				Bullet9->Create(2, "tank\\bullet9", "fa2040\\cleocopter\\bullet1.png");
				Bullet9->AttachModel(RightMissileModel);
				Bullet9->Scaling = glm::vec3(10, 6, 3)*mscale;
				Bullet9->Position = glm::vec3(pos - dist, 0.0f, 0.0f);
				Bullet9->Rotation = glm::vec3(0, 0, 0);
				Bullet9->Visible = 1;

				// add it to overlays manager

				vml::OverlaysManager->Add(Bullet9);

				// bullet

				Bullet10 = new vml::overlays::TexturedQuadFan();
				Bullet10->Create(2, "tank\\bullet10", "fa2040\\cleocopter\\bullet1.png");
				Bullet10->AttachModel(RightMissileModel);
				Bullet10->Scaling = glm::vec3(10, 6, 3)*mscale;
				Bullet10->Position = glm::vec3(pos - dist * 2, 0.0f, 0.0f);
				Bullet10->Rotation = glm::vec3(0, 0, 0);
				Bullet10->Visible = 1;

				// add it to overlays manager

				vml::OverlaysManager->Add(Bullet10);

				// bullet

				Bullet11 = new vml::overlays::TexturedQuadFan();
				Bullet11->Create(2, "tank\\bullet11", "fa2040\\cleocopter\\bullet1.png");
				Bullet11->AttachModel(RightMissileModel);
				Bullet11->Scaling = glm::vec3(10, 6, 3)*mscale;
				Bullet11->Position = glm::vec3(pos - dist * 3, 0.0f, 0.0f);
				Bullet11->Rotation = glm::vec3(0, 0, 0);
				Bullet11->Visible = 1;

				// add it to overlays manager

				vml::OverlaysManager->Add(Bullet11);

				// bullet

				Bullet12 = new vml::overlays::TexturedQuadFan();
				Bullet12->Create(2, "tank\\bullet12", "fa2040\\cleocopter\\bullet1.png");
				Bullet12->AttachModel(RightMissileModel);
				Bullet12->Scaling = glm::vec3(10, 6, 3)*mscale;
				Bullet12->Position = glm::vec3(pos - dist * 4, 0.0f, 0.0f);
				Bullet12->Rotation = glm::vec3(0, 0, 0);
				Bullet12->Visible = 1;

				// add it to overlays manager

				vml::OverlaysManager->Add(Bullet12);

				// bullet

				Bullet13 = new vml::overlays::TexturedQuadFan();
				Bullet13->Create(2, "tank\\bullet13", "fa2040\\cleocopter\\bullet1.png");
				Bullet13->AttachModel(RightMissileModel);
				Bullet13->Scaling = glm::vec3(10, 6, 3)*mscale;
				Bullet13->Position = glm::vec3(pos - dist * 5, 0.0f, 0.0f);
				Bullet13->Rotation = glm::vec3(0, 0, 0);
				Bullet13->Visible = 1;

				// add it to overlays manager

				vml::OverlaysManager->Add(Bullet13);

				// bullet

				Bullet14 = new vml::overlays::TexturedQuadFan();
				Bullet14->Create(2, "tank\\bullet14", "fa2040\\cleocopter\\bullet1.png");
				Bullet14->AttachModel(RightMissileModel);
				Bullet14->Scaling = glm::vec3(10, 6, 3)*mscale;
				Bullet14->Position = glm::vec3(pos - dist * 6, 0.0f, 0.0f);
				Bullet14->Rotation = glm::vec3(0, 0, 0);
				Bullet14->Visible = 1;

				// add it to overlays manager

				vml::OverlaysManager->Add(Bullet14);

				// set intial bullet state

				Bullet1->Visible = false;
				Bullet2->Visible = false;
				Bullet3->Visible = false;
				Bullet4->Visible = false;
				Bullet5->Visible = false;
				Bullet6->Visible = false;
				Bullet7->Visible = false;

				Bullet8->Visible  = false;
				Bullet9->Visible  = false;
				Bullet10->Visible = false;
				Bullet11->Visible = false;
				Bullet12->Visible = false;
				Bullet13->Visible = false;
				Bullet14->Visible = false;

			}

			// ------------------------------------------------------------------------------------

			void SetInitialPath( const float start, const float dist)
			{
				LeftLimit = start;
				RightLimit = LeftLimit + dist;
			}

			// ------------------------------------------------------------------------------------

			void FollowPath(vml::views::View* view, float deltatime, float zdepth)
			{
				float L = RightLimit - LeftLimit;
				glm::vec3 pos = RootModel->GetPosition();
				float omega = 3;

				// path following

				if (PathState == 0)
				{
					PathDir = 1;

					float v = Velocity * PathT;
				
					RootModel->MoveX(v);
				
					float angularspeed = -v * omega;
					FrontLeftTyreModel->RotateRoll(angularspeed);
					FrontRightTyreModel->RotateRoll(angularspeed);
					RearLeftTyreModel->RotateRoll(angularspeed);
					RearRightTyreModel->RotateRoll(angularspeed);

					float t = (pos.x - LeftLimit) / L;

				//	vml::os::Trace("0 : %f\n", t);

					if (t > 0.1)
					{
						PathState = 1;
						PathT = 0;
						Velocity = v;
					}
				}

				if (PathState == 1)
				{

					RootModel->MoveX(Velocity);

					float angularspeed = -Velocity * omega;
					FrontLeftTyreModel->RotateRoll(angularspeed);
					FrontRightTyreModel->RotateRoll(angularspeed);
					RearLeftTyreModel->RotateRoll(angularspeed);
					RearRightTyreModel->RotateRoll(angularspeed);

					float t = (pos.x - LeftLimit) / L;

			//		vml::os::Trace("1 : %f\n", t);

					if (t > 0.9f)
					{
						PathState = 2;
						PathT = 0;
					}
				}

				if (PathState == 2)
				{
					float v = Velocity - Velocity * PathT;

					RootModel->MoveX(v);

					float angularspeed = -v * omega;
					FrontLeftTyreModel->RotateRoll(angularspeed);
					FrontRightTyreModel->RotateRoll(angularspeed);
					RearLeftTyreModel->RotateRoll(angularspeed);
					RearRightTyreModel->RotateRoll(angularspeed);

					float t = (pos.x - LeftLimit) / L;

		//			vml::os::Trace("2 : %f\n", t);

					if (t > 1)
					{
						PathState = 3;
						PathT = 0;
						Velocity =-Speed;
					}
				}

				if (PathState == 3)
				{
					PathDir = -1;

					float v = Velocity * PathT;

					RootModel->MoveX(v);
					float angularspeed = -v * omega;
					FrontLeftTyreModel->RotateRoll(angularspeed);
					FrontRightTyreModel->RotateRoll(angularspeed);
					RearLeftTyreModel->RotateRoll(angularspeed);
					RearRightTyreModel->RotateRoll(angularspeed);

					float t = (RightLimit - pos.x) / L;

	//				vml::os::Trace("3 : %f\n", t);

					if (t > 0.1f)
					{
						PathState = 4;
						PathT = 0;
						Velocity = v;
					}
				}

				if (PathState == 4)
				{
					RootModel->MoveX(Velocity);

					float angularspeed = -Velocity * omega;
					FrontLeftTyreModel->RotateRoll(angularspeed);
					FrontRightTyreModel->RotateRoll(angularspeed);
					RearLeftTyreModel->RotateRoll(angularspeed);
					RearRightTyreModel->RotateRoll(angularspeed);

					float t = (RightLimit - pos.x) / L;

				//	vml::os::Trace("4 : %f\n", t);

					if (t > 0.9f)
					{
						PathState = 5;
						PathT = 0;
					}
				}

				if (PathState == 5)
				{
					float v = Velocity - Velocity * PathT;

					RootModel->MoveX(v);

					float angularspeed = -v * omega;
					FrontLeftTyreModel->RotateRoll(angularspeed);
					FrontRightTyreModel->RotateRoll(angularspeed);
					RearLeftTyreModel->RotateRoll(angularspeed);
					RearRightTyreModel->RotateRoll(angularspeed);

					float t = (RightLimit - pos.x) / L;

					//		vml::os::Trace("5 : %f\n", t);

					if (t > 1)
					{
						PathState = 0;
						PathT = 0;
						Velocity = Speed;
					}
				}

				PathT += deltatime;

			}

			// ------------------------------------------------------------------------------------

			void AlignTurretToPlayer(const glm::vec3 &s)
			{
				const glm::vec3 &tup = TurretModel->GetUpVector();
				const glm::vec3 &tright = TurretModel->GetRightVector();
				const glm::vec3 &tpos = TurretModel->GetTransformedPosition();
				glm::vec3 u = tpos - s;
				float h = u.x*tup.x + u.y*tup.y + u.z*tup.z;
				//	glm::vec3 i = s + h * up;			// intersection point
				//	glm::vec3 j = i - pos;				// vector from intersection point ot origin
				glm::vec3 j = s + h * tup - tpos;
				float denum = sqrtf(j.x*j.x + j.y*j.y + j.z*j.z);
				if (denum > -vml::math::EPSILON && denum < vml::math::EPSILON)
					denum = vml::math::EPSILON;
				denum = 1.0f / denum;
				j.x *= denum;
				j.y *= denum;
				j.z *= denum;
				float t = -j.x*tright.x - j.y*tright.y - j.z*tright.z;
				float eps = 0.0001f;

				if (t < 1 - eps || t > 1 + eps)
				{
					TurretModel->RotatePitch(0.1f);
				}

				const glm::vec3 up = LeftMissileModel->GetUpVector();
				const glm::vec3 &pos = LeftMissileModel->GetTransformedPosition();
				float rspeed = 0.1f;
				float angle = LeftMissileModel->GetAngles().z*vml::math::RADTODEG;

				u = pos - s;
				h = u.x*up.x + u.y*up.y + u.z*up.z;

				if (h > 0)
				{
					angle += rspeed;

					if (angle > 15) angle = 15;

					LeftMissileModel->SetRollAngle(angle);
					RightMissileModel->SetRollAngle(angle);

				}
				else
				{
					angle -= rspeed;

					if (angle < -45) angle = -45;

					LeftMissileModel->SetRollAngle(angle);
					RightMissileModel->SetRollAngle(angle);

				}

			}

			// ------------------------------------------------------------------------------------

			void ChasePlayer(vml::views::View *view, fa2040::CleoCopter *player, float deltatime,const glm::vec3 &gunpos, const glm::vec3 &gundir)
			{

				if (FirePressed)
				{
					
					float t1, t2;
					float s1, s2;
					glm::vec3 u1, u2;
					glm::vec3 v1, v2;

					vml::geo3d::collisions::EllipsoidCollider *nearestcollider=nullptr;

					{
				//		vml::DebugRender.DrawPoint(player->GetFrontCollider()->GetPosition(), vml::colors::Green, view);


						NearestHitPoint = glm::vec3(0, 0, 0);

						// enlarge sliglthy ellipsoid ranges to better catch up player

						int coltest0 = vml::geo3d::intersections::EllipsoidVsRay(player->GetFrontCollider()->GetPosition(),
																				player->GetFrontCollider()->GetRightVector(),
																				player->GetFrontCollider()->GetUpVector(),
																				player->GetFrontCollider()->GetForwardVector(),
																				player->GetFrontCollider()->GetRadii()*1.5f,
																				gunpos, gundir,
																				t1, t2,
																				u1, u2);

						int coltest1 = vml::geo3d::intersections::EllipsoidVsRay(player->GetRotorCollider()->GetPosition(),
																				player->GetRotorCollider()->GetRightVector(),
																				player->GetRotorCollider()->GetUpVector(),
																				player->GetRotorCollider()->GetForwardVector(),
																				player->GetRotorCollider()->GetRadii()*1.5f,
																				gunpos, gundir,
																				s1, s2,
																				v1, v2);
																			
						//	if (coltest0 == vml::geo3d::intersections::DO_INTERSECTS)
						//	{
						//		vml::DebugRender.DrawPoint(u1, vml::colors::Green, view);
						//		vml::DebugRender.DrawColliderEllipsoid(player->GetFrontCollider(), view);
						//	}

						//	if (coltest1 == vml::geo3d::intersections::DO_INTERSECTS)
						//	{
						//		vml::DebugRender.DrawPoint(u1, vml::colors::Green, view);
						//		vml::DebugRender.DrawColliderEllipsoid(player->GetRotorCollider(), view);
						//	}

						// if both colliders are hit , determine the nearest

						if (coltest0 == vml::geo3d::intersections::DO_INTERSECTS &&
							coltest1 == vml::geo3d::intersections::DO_INTERSECTS)
						{
							const glm::vec3 &playerpos = player->GetRootModel()->GetPosition();
							float playerradius = player->GetRootModel()->GetRadius();

							if (t1 < s1)
							{
								if (t1 > 0)
								{
									nearestcollider = player->GetFrontCollider();
									NearestHitPoint = u1;
								}
							}
							else
							{
								if (s1 > 0)
								{
									nearestcollider = player->GetRotorCollider();
									NearestHitPoint = v1;
								}
							}

						}

						if (coltest0 == vml::geo3d::intersections::DO_INTERSECTS &&
							coltest1 == vml::geo3d::intersections::DO_NOT_INTERSECTS)
						{
							//		vml::DebugRender.DrawSphere(playerpos, playerradius * 2, vml::colors::Yellow, view);

							if (t1 > 0)
							{
								nearestcollider = player->GetFrontCollider();
								NearestHitPoint = u1;
							}
						}

						if (coltest0 == vml::geo3d::intersections::DO_NOT_INTERSECTS &&
							coltest1 == vml::geo3d::intersections::DO_INTERSECTS)
						{

							//		vml::DebugRender.DrawSphere(playerpos, playerradius * 2, vml::colors::Yellow, view);

							if (s1 > 0)
							{
								nearestcollider = player->GetRotorCollider();
								NearestHitPoint = v1;
							}
						}

					}

					if (nearestcollider)
					{
						//		vml::DebugRender.DrawSphere(playerpos, playerradius * 2, vml::colors::Yellow, view);
						//		vml::DebugRender.DrawColliderEllipsoid(nearestcollider, view);
						//		vml::DebugRender.DrawPoint(NearestHitPoint, vml::colors::Green, view);

						PlayerHit = 1;

					}
					
				}
				
				ProcessPlayerCollision(view, player, deltatime);

			}

			// ------------------------------------------------------------------------------------

			void ProcessPlayerCollision(vml::views::View *view, fa2040::CleoCopter *player, float deltatime)
			{
				float r0 = Object->GetRadius();
				float r1 = player->Get3DObject()->GetRadius();

				glm::vec3 d = Object->GetPosition() - player->Get3DObject()->GetPosition();

				// squared distance comparison

				float l = d.x*d.x + d.y*d.y + d.z*d.z;

				if (l < r0 * r0 + r1 * r1 + 2 * r0 * r1)
				{
					vml::geo3d::collisions::MTV &mtv = player->Mtv;

					float d0 = sqrtf(l) - r0 - r1;

					if (d0 < -vml::math::EPSILON || d0 > vml::math::EPSILON)
					{
						mtv.Distance = d0;
						mtv.Normal = d / d0;
						mtv.ContactPoint = glm::vec3(0, 0, 0);
						mtv.SurfaceNormal = glm::vec3(0, 0, 0);
						mtv.HasContactPoints = false;

						if (ApproxFrontCollider.Transform(FrontCollider->GetPosition(),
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
							// draw approx ellipsoid for debugging

	//						vml::DebugRender.DrawColliderApproxEllipsoid(&ApproxFrontCollider, view);

							//  restrict movement to xy plane

							player->Get3DObject()->Move(glm::vec3(mtv.Distance*mtv.Normal.x, mtv.Distance*mtv.Normal.y, 0));

							glm::vec3 &Velocity = player->Get3DObject()->GetVelocity();

							// velocity is bound to xy plane

							Velocity = mtv.SurfaceNormal *  glm::length(Velocity) * player->Get3DObject()->GetRestitutionFactor()*1.5f;
							Velocity.z = 0.0f;

							// resolve bump animation using normal direction

							if (mtv.SurfaceNormal.x > 0) player->SetBumpFlag(fa2040::CleoCopter::BUMP_RIGHT);
							if (mtv.SurfaceNormal.x < 0) player->SetBumpFlag(fa2040::CleoCopter::BUMP_LEFT);
							if (mtv.SurfaceNormal.y > 0) player->SetBumpFlag(fa2040::CleoCopter::BUMP_UP);
							if (mtv.SurfaceNormal.y < 0) player->SetBumpFlag(fa2040::CleoCopter::BUMP_DOWN);

						}
					}
				}
			}

			// ------------------------------------------------------------------------------------

			void HitAnim(const glm::vec3& impactpoint)
			{
				if (HitAnimState == 0)
				{

					float sign = ((double)rand() / (RAND_MAX)) + 1;
					RootModel->Rotation.z += sign * 0.025f*sin(15 * HitAnimCounter*vml::math::DEGTORAD);

					// vibration hit

					float angle = RootModel->Rotation.z*vml::math::DEGTORAD;
					float rspeed = 3.5f;

					if (angle > 0)
					{
						angle -= rspeed;
						if (angle < -1) angle = 0;
						RootModel->SetRollAngle(angle);
					}
					else if (angle < 0)
					{
						angle += rspeed;
						if (angle < 1) angle = 0;
						RootModel->SetRollAngle(angle);
					}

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
						/*
						vml::BillboardedTexturedSparkEmitter->QuadSize = 0.6f;
						vml::BillboardedTexturedSparkEmitter->AddSphereEmitter(SparkPoints,
																				SparkSize,
																				SparkSpeed,
																				SparkSpeedDeviation*0.4f,
																				impactpoint,
																				SparkLifeSpan * 0.5f,
																				RootModel->GetRightVector(),
																				glm::vec3(0, -9.8f, 0));
*/
						vml::TexturedSparkEmitter->AddSphereEmitter(24, SparkSize / 2, 10, 5, impactpoint, 2.0, RootModel->GetRightVector(), Elongazion);

					}
				}
			
			}
		
			// -------------------------------------------------------------------

			void ResetGun()
			{
			
				float angle = TurretModel->GetAngles().y*vml::math::RADTODEG;
				float rspeed = 0.1f;

				if (angle > 0)
				{
					angle -= rspeed;
					TurretModel->SetPitchAngle(angle);
				}
				else
				{
					angle += rspeed;
					TurretModel->SetPitchAngle(angle);
				}

				angle = LeftMissileModel->GetAngles().z*vml::math::RADTODEG;

				if (angle < 0)
				{
					angle += rspeed;
					LeftMissileModel->SetRollAngle(angle);
					RightMissileModel->SetRollAngle(angle);

				}
			}
			
			// -------------------------------------------------------------

			void SetSpeed(float speed)
			{
				Speed = speed;
			}
		
			// -------------------------------------------------------------

			bool IsObjectInFrustum(const vml::objects::Object3d *object)
			{
				glm::vec3 p = object->GetPosition()-RootModel->GetPosition();
				float l = p.x*p.x + p.y*p.y + p.z*p.z;
				if ( l<GiveUpDistance*GiveUpDistance)
					return true;
				return false;
			}
	
			// ---------------------------------------------------------------
			//
		
			bool IsFiring() const
			{
				return FirePressed == 1;
			}
		
			bool IsPlayerHit() const
			{
				return PlayerHit;
			}
		
			const glm::vec3& GetNearestHitPoint() const
			{
				return NearestHitPoint;
			}
		
			float GetGiveUpDistance() const
			{
				return GiveUpDistance;
			}
		
			// ---------------------------------------------------
			// spark at a specific point

			void Spark(const glm::vec3 &position, const glm::vec3& normal)
			{
				vml::TexturedSparkEmitter->AddSphereEmitter(8, SparkSize / 10, 10, 5, position, 0.8, normal, Elongazion);
			}

			// ---------------------------------------------------
			// ctor / dtor

			Tank()
			{

				// flight control

				Speed      =  0.1f;
				Velocity   =  Speed;
				RightLimit =  0;
				LeftLimit  =  0;
				GiveUpDistance = 150;
				BulletCutOffDist = -173;
				Elongazion = 15;
			
				// sparks

				SparkSize = 1;
				SparkPoints = 24;
				SparkSpeed = 15;
				SparkSpeedDeviation = 6;
				SparkLifeSpan = 2.88;

				// internal

				Object = nullptr;
				RootModel = nullptr;
				LeftTrackModel = nullptr;
				RightTrackModel = nullptr;
				TurretModel = nullptr;
				LeftMissileModel = nullptr;
				RightMissileModel = nullptr;
				FrontRightTyreModel = nullptr;
				FrontLeftTyreModel = nullptr;
				RearRightTyreModel = nullptr;
				RearLeftTyreModel = nullptr;

				FrontCollider = nullptr;
				GunMuzzleFlash0 = nullptr;
				GunMuzzleFlash1 = nullptr;
				Bullet1 = nullptr;
				Bullet2 = nullptr;
				Bullet3 = nullptr;
				Bullet4 = nullptr;
				Bullet5 = nullptr;
				Bullet6 = nullptr;
				Bullet7 = nullptr;
				Bullet8 = nullptr;
				Bullet9 = nullptr;
				Bullet10 = nullptr;
				Bullet11 = nullptr;
				Bullet12 = nullptr;
				Bullet13 = nullptr;
				Bullet14 = nullptr;

				FirePressed = false;
				PlayerHit = false;
			
				PathState = 0;
				PathT = 0;
				PathDir = 0;

				HitAnimState = false;
				HitAnimIterations = 100;
				HitAnimCounter = 0;

			}

			~Tank()
			{
			}

	};

}
