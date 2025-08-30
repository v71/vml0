#pragma once

//#include <vml2.0/math/angles.h>

namespace fa2040
{

	class Drone
	{
		private:

			// alngular control

			float									   Alpha;
			float									   Phi;
			float									   Theta;
			float									   PrevAlpha;
			float									   PrevPhi;
			float									   PrevTheta;
			float									   dAlpha;
			float									   dPhi;
			float									   dTheta;
			float									   K;
			float									   TurnSpeed;
			float									   PitchLimit;
			float									   AlphaLimit;
			float									   AccY;
			float									   Damping;
			int										   Direction;
			int										   TurningMode;
			int										   HitJerk;
			bool									   HitAnimState;
			int										   HitAnimCounter;
			int										   HitAnimIterations;
			bool									   UpKeyPressed;
			bool									   DownKeyPressed;
			bool									   LeftKeyPressed;
			bool									   RightKeyPressed;
			int										   ScanningLaserState;
			float									   ScanningLaserSpeed;
			float									   Elongazion;

			// firing

			bool									   FirePressed;
			bool									   PlayerHit;
			float									   BulletCutOffDist;
			glm::vec3								   NearestHitPoint;

			// sparks

			float									   SparkSize;
			float									   SparkPoints;
			float									   SparkSpeed;
			float									   SparkSpeedDeviation;
			float									   SparkLifeSpan;

			// jet control

			float									   FlameRotationSpeed;
			float									   NormalFlameRotationSpeed;
			float									   SpeedBoostFactor;
			float									   SpeedExpSlowDown;

			// patrolling

			int										   PathIndex;
			int										   PathState;
			float									   PathT;
			glm::vec3								   PathDir;
			float									   Speed;
			float									   LastSpeed;
			float									   PathTime;
			float								       GiveUpDistance;
			int										   SlowDown;
			int										   MaxPatrolPathCount;
			int										   PatrolState;
			int										   PatrolPathTriStart;
			int										   PatrolPathTriEnd;
			int										   PatrolPathCount;
			int										   InitialPathTriStart;
			int										   InitialPathTriEnd;
			glm::vec3							      *PatrolPath;
			float									   AvoidSphereRadius;

			// models

			vml::objects::Object3d					  *Object;
			vml::models::Model3d					  *RootModel;
			vml::models::Model3d					  *GunModel;
			vml::models::Model3d					  *LeftJetModel;
			vml::models::Model3d				      *RightJetModel;

			// colliders
			
			vml::geo3d::collisions::EllipsoidCollider *FrontCollider;
	
			// overlays

			vml::overlays::TexturedQuadFan  *GunMuzzleFlash;
			vml::overlays::TexturedQuadFan  *JetFlame1;
			vml::overlays::TexturedQuadFan  *JetFlame2;
			vml::overlays::TexturedQuadFan  *Bullet1;
			vml::overlays::TexturedQuadFan  *Bullet2;
			vml::overlays::TexturedQuadFan  *Bullet3;
			vml::overlays::TexturedQuadFan  *Bullet4;
			vml::overlays::TexturedQuadFan  *Bullet5;
			vml::overlays::TexturedQuadFan  *Bullet6;
			vml::overlays::TexturedQuadFan  *Bullet7;
					
			// ------------------------------------------------------------------------------------

			void SpeedControl(float deltatime)
			{

				if (SlowDown == 1)
				{
					Speed = LastSpeed * exp(-PathTime * SpeedExpSlowDown);
					PathTime += deltatime;

					if (Speed < 0.01f)
					{
						Speed = 0.0f;
						PathTime = 0.0f;
						SlowDown = 2;
					}
				}

				// remuse motion

				if (SlowDown == 3)
				{
					Speed = LastSpeed * (1 - exp(-PathTime / 0.0025f));
					PathTime += deltatime;
					float ds = Speed - LastSpeed;
					if (ds > -vml::math::EPSILON && ds < vml::math::EPSILON)
					{
						Speed = LastSpeed;
						PathTime = 0.0f;
						SlowDown = 0;
					}
				}

				// speed bost

				if (SlowDown == 4)
				{
					Speed               = LastSpeed * SpeedBoostFactor;
					FlameRotationSpeed  = 2.0f;
					JetFlame1->Scaling  = glm::vec3(10, 5, 5)*2.0f;
					JetFlame2->Scaling  = glm::vec3(10, 5, 5)*2.0f;
					JetFlame1->Position = glm::vec3(15, 0, 0);
					JetFlame2->Position = glm::vec3(15, 0, 0);
				}

			}

			// -------------------------------------------------------------------

			void AlignGunToPlayer(const glm::vec3 &s)
			{
				// eliminare la funzione per getgunmodel con il puntatore

				const glm::vec3 &up = GunModel->GetUpVector();
				const glm::vec3 &pos = GunModel->GetTransformedPosition();
				glm::vec3 u = pos - s;
				float h = u.x*up.x + u.y*up.y + u.z*up.z;
				float rspeed = 0.1f;
				float angle = GunModel->GetAngles().z*vml::math::RADTODEG;
				if (h > 0)
				{
					angle += rspeed;
					if (angle > 24) angle = 24;
					GunModel->SetRollAngle(angle);
				}
				else
				{
					angle -= rspeed;
					if (angle < -24) angle = -24;
					GunModel->SetRollAngle(angle);
				}
			}

			// -------------------------------------------------------------------
			// Controller

			void Controller4(vml::views::View *view, float deltatime, const glm::vec3& u)
			{

				float alpha;
				float dp;
				float rlimit0;
				float rlimit1;
				glm::vec3 v;

				v = RootModel->GetRightVector();
				
				// u is vector for aiming to player

				dp = u.x*v.x + u.y*v.y + u.z*v.z;

				Theta = LeftJetModel->Rotation.z;
				Phi = RootModel->Rotation.y;
				Alpha = RootModel->Rotation.z;

				rlimit0 = 15.0f * vml::math::DEGTORAD;
				rlimit1 = rlimit0 + 30.0f * vml::math::DEGTORAD;

				JetFlame1->Rotation.x += FlameRotationSpeed;
				JetFlame2->Rotation.x += FlameRotationSpeed;

				// compute directions according to angle alpha

				if (TurningMode == 0)
				{

					if (u.y > 0)
					{
						// linearized acos 

						alpha = (1 - dp) * vml::math::PIDIV2;
						//	alpha = ACos(dp)*vml::math::RADTODEG;
					}
					else
					{
						// linearized acos 

						alpha = vml::math::PIMUL2 - (1 - dp)* vml::math::PIDIV2;
						//	alpha = 360 - ACos(dp)*vml::math::RADTODEG;
					}

					if (alpha < vml::math::PIDIV2)
					{
						UpKeyPressed = 0;
						DownKeyPressed = 0;
						RightKeyPressed = 0;
						LeftKeyPressed = 0;
						TurningMode = 1;
					}

					if (alpha > 3 * vml::math::PI / 2)
					{
						UpKeyPressed = 0;
						DownKeyPressed = 0;
						RightKeyPressed = 0;
						LeftKeyPressed = 0;
						TurningMode = 1;
					}

					if (alpha > vml::math::PIDIV2 && alpha < vml::math::PI - rlimit1)
					{
						UpKeyPressed = 1;
						DownKeyPressed = 0;
						RightKeyPressed = 0;
						LeftKeyPressed = 0;
					}

					if (alpha > vml::math::PI - rlimit1 && alpha < vml::math::PI - rlimit0)
					{
						UpKeyPressed = 1;
						DownKeyPressed = 0;
						RightKeyPressed = 0;
						LeftKeyPressed = 1;
					}

					if (alpha > vml::math::PI - rlimit0 && alpha < vml::math::PI + rlimit0)
					{
						UpKeyPressed = 0;
						DownKeyPressed = 0;
						RightKeyPressed = 0;
						LeftKeyPressed = 1;
					}

					if (alpha > vml::math::PI + rlimit0 && alpha < 4 * vml::math::PI / 3)
					{
						UpKeyPressed = 0;
						DownKeyPressed = 1;
						RightKeyPressed = 0;
						LeftKeyPressed = 1;
					}

					if (alpha > 4 * vml::math::PI / 3 && alpha < 3 * vml::math::PI / 2)
					{
						UpKeyPressed = 0;
						DownKeyPressed = 1;
						RightKeyPressed = 0;
						LeftKeyPressed = 0;
					}

				}

				if (TurningMode == 1)
				{

					RightKeyPressed = 1;
					LeftKeyPressed = 0;
					UpKeyPressed = 0;
					DownKeyPressed = 0;

					if (RootModel->Rotation.z <= -vml::math::PI)
						TurningMode = 2;

				}

				if (TurningMode == 2)
				{

					if (u.y > 0)
					{
						// linearized acos 

						alpha = (1 - dp) * vml::math::PIDIV2;
						//	alpha = ACos(dp)*vml::math::RADTODEG;
					}
					else
					{
						// linearized acos 

						alpha = vml::math::PIMUL2 - (1 - dp) * vml::math::PIDIV2;
						//	alpha = 360 - ACos(dp)*vml::math::RADTODEG;
					}

					if (alpha < vml::math::PIDIV2)
					{
						UpKeyPressed = 0;
						DownKeyPressed = 0;
						RightKeyPressed = 0;
						LeftKeyPressed = 0;
						TurningMode = 3;
					}

					if (alpha > 3 * vml::math::PI / 2)
					{
						UpKeyPressed = 0;
						DownKeyPressed = 0;
						RightKeyPressed = 0;
						LeftKeyPressed = 0;
						TurningMode = 3;
					}

					if (alpha > vml::math::PIDIV2 && alpha < vml::math::PI - rlimit1)
					{
						UpKeyPressed = 1;
						DownKeyPressed = 0;
						RightKeyPressed = 0;
						LeftKeyPressed = 0;
					}

					if (alpha > vml::math::PI - rlimit1 && alpha < vml::math::PI - rlimit0)
					{
						UpKeyPressed = 1;
						DownKeyPressed = 0;
						RightKeyPressed = 1;
						LeftKeyPressed = 0;
					}

					if (alpha > vml::math::PI - rlimit0 && alpha < vml::math::PI + rlimit0)
					{
						UpKeyPressed = 0;
						DownKeyPressed = 0;
						RightKeyPressed = 1;
						LeftKeyPressed = 0;

					}

					if (alpha > vml::math::PI + rlimit0 && alpha < 4 * vml::math::PI / 3)
					{
						UpKeyPressed = 0;
						DownKeyPressed = 1;
						RightKeyPressed = 1;
						LeftKeyPressed = 0;
					}

					if (alpha > 4 * vml::math::PI / 3 && alpha < 3 * vml::math::PI / 2)		// 240 < alpha < 270
					{
						UpKeyPressed = 0;
						DownKeyPressed = 1;
						RightKeyPressed = 0;
						LeftKeyPressed = 0;
					}

				}

				if (TurningMode == 3)
				{
					RightKeyPressed = 0;
					LeftKeyPressed = 1;
					UpKeyPressed = 0;
					DownKeyPressed = 0;

					if (RootModel->Rotation.z > 0)
						TurningMode = 0;
				}

				// 

				float f = deltatime * 4000.0f * Damping;
				K = 0.0025f * f;
				float dtSpeed = TurnSpeed * vml::math::DEGTORAD * f;
				AlphaLimit = K * vml::math::PIDIV4;
				float da = K * RootModel->Rotation.x;
				float ds = 0.005f;

				// add Yaw 

				if (RightKeyPressed && PatrolState != 1)
				{
					RootModel->Rotation.x += dtSpeed;
				}

				if (LeftKeyPressed && PatrolState != 2)
				{
					RootModel->Rotation.x -= dtSpeed;
				}

				// Roll control

				if (RootModel->Rotation.z >= 0 && RootModel->Rotation.x <= 0)
				{
					RootModel->Rotation.z = 0;
					RootModel->Rotation.x -= da;
					PatrolState = 2;
				}

				// inclination when going left or right

				if (RootModel->Rotation.z <= -vml::math::PI && RootModel->Rotation.x >= 0)
				{
					RootModel->Rotation.z = -vml::math::PI;
					RootModel->Rotation.x -= da;
					PatrolState = 1;
				}

				// Roll control at border conditions

				if (RootModel->Rotation.z == 0.0f && RootModel->Rotation.x >= 0)
					PatrolState = 0;

				if (RootModel->Rotation.z == -vml::math::PI && RootModel->Rotation.x <= 0)
					PatrolState = 0;

				// transition state from left to right 

				if (PatrolState == 0)
				{
					// inclination

					RootModel->Rotation.z -= da;

					// roll impulse 

					if (dAlpha >= -AlphaLimit && dAlpha <= AlphaLimit)
						RootModel->Rotation.x -= da;

				}

				// up and down controls

				if (TurningMode == 0)
				{
					float dr;

					if (u.x > -vml::math::EPSILON && u.x < vml::math::EPSILON)
						dr = (Theta - atan(u.y / vml::math::EPSILON))*ds;
					else
						dr = (Theta - atan(u.y / u.x))*ds;

					LeftJetModel->Rotation.z -= dr;
					RightJetModel->Rotation.z -= dr;
				}

				if (TurningMode == 2)
				{

					float dr;

					if (u.x > -vml::math::EPSILON && u.x < vml::math::EPSILON)
						dr = (Theta + atan(u.y / vml::math::EPSILON))*ds;
					else
						dr = (Theta + atan(u.y / u.x))*ds;

					LeftJetModel->Rotation.z -= dr;
					RightJetModel->Rotation.z -= dr;
				}

				// transition state

				if (TurningMode == 1)
				{

					float dr = (Theta + vml::math::PI)*ds;
					LeftJetModel->Rotation.z -= dr;
					RightJetModel->Rotation.z -= dr;
				}

				if (TurningMode == 3)
				{
					float dr = (Theta + vml::math::PI)*ds;
					LeftJetModel->Rotation.z -= dr;
					RightJetModel->Rotation.z -= dr;
				}

				// rotate jets when stopping

				if (SlowDown == 2 || SlowDown == 1)
				{
					float dr = (PitchLimit)*ds;
					LeftJetModel->Rotation.z -= dr;
					RightJetModel->Rotation.z -= dr;
				}

				// cap jet angles

				if (LeftJetModel->Rotation.z <= -PitchLimit) LeftJetModel->Rotation.z = -PitchLimit;
				if (LeftJetModel->Rotation.z >= PitchLimit) LeftJetModel->Rotation.z = PitchLimit;

				if (RightJetModel->Rotation.z <= -PitchLimit) RightJetModel->Rotation.z = -PitchLimit;
				if (RightJetModel->Rotation.z >= PitchLimit) RightJetModel->Rotation.z = PitchLimit;

				//  fire control

				if (FirePressed)
				{

					float speed = 0.4f;

					GunMuzzleFlash->Rotation += glm::vec3(1, 0, 0);
					GunMuzzleFlash->Visible = true;

					Bullet1->Visible = 1;
					Bullet1->Position -= glm::vec3(speed, 0, 0);
					if (Bullet1->Position.x < BulletCutOffDist) Bullet1->Position = glm::vec3(-9, 0.3f, 0);

					Bullet2->Visible = 1;
					Bullet2->Position -= glm::vec3(speed, 0, 0);
					if (Bullet2->Position.x < BulletCutOffDist) Bullet2->Position = glm::vec3(-9, 0.3f, 0);

					Bullet3->Visible = 1;
					Bullet3->Position -= glm::vec3(speed, 0, 0);
					if (Bullet3->Position.x < BulletCutOffDist) Bullet3->Position = glm::vec3(-9, 0.3f, 0);

					Bullet4->Visible = 1;
					Bullet4->Position -= glm::vec3(speed, 0, 0);
					if (Bullet4->Position.x < BulletCutOffDist) Bullet4->Position = glm::vec3(-9, 0.3f, 0);

					Bullet5->Visible = 1;
					Bullet5->Position -= glm::vec3(speed, 0, 0);
					if (Bullet5->Position.x < BulletCutOffDist) Bullet5->Position = glm::vec3(-9, 0.3f, 0);

					Bullet6->Visible = 1;
					Bullet6->Position -= glm::vec3(speed, 0, 0);
					if (Bullet6->Position.x < BulletCutOffDist) Bullet6->Position = glm::vec3(-9, 0.3f, 0);

					Bullet7->Visible = 1;
					Bullet7->Position -= glm::vec3(speed, 0, 0);
					if (Bullet7->Position.x < BulletCutOffDist) Bullet7->Position = glm::vec3(-9, 0.3f, 0);

					if (PlayerHit)
					{

						glm::vec3 bulletpos;
						float dp;
						
						glm::vec3 gunpos = GunModel->GetTransformedPosition();
						glm::vec3 gundir = GunModel->GetRightVector();

						bulletpos = Bullet1->GetTransformedPosition() - NearestHitPoint;
						dp = (gundir.x*bulletpos.x + gundir.y*bulletpos.y + gundir.z*bulletpos.z);
						if (dp < 0) Bullet1->Visible = 0;

						bulletpos = Bullet2->GetTransformedPosition() - NearestHitPoint;
						dp = (gundir.x*bulletpos.x + gundir.y*bulletpos.y + gundir.z*bulletpos.z);
						if (dp < 0) Bullet2->Visible = 0;

						bulletpos = Bullet3->GetTransformedPosition() - NearestHitPoint;
						dp = (gundir.x*bulletpos.x + gundir.y*bulletpos.y + gundir.z*bulletpos.z);
						if (dp < 0) Bullet3->Visible = 0;

						bulletpos = Bullet4->GetTransformedPosition() - NearestHitPoint;
						dp = (gundir.x*bulletpos.x + gundir.y*bulletpos.y + gundir.z*bulletpos.z);
						if (dp < 0) Bullet4->Visible = 0;

						bulletpos = Bullet5->GetTransformedPosition() - NearestHitPoint;
						dp = (gundir.x*bulletpos.x + gundir.y*bulletpos.y + gundir.z*bulletpos.z);
						if (dp < 0) Bullet5->Visible = 0;

						bulletpos = Bullet6->GetTransformedPosition() - NearestHitPoint;
						dp = (gundir.x*bulletpos.x + gundir.y*bulletpos.y + gundir.z*bulletpos.z);
						if (dp < 0) Bullet6->Visible = 0;

						bulletpos = Bullet7->GetTransformedPosition() - NearestHitPoint;
						dp = (gundir.x*bulletpos.x + gundir.y*bulletpos.y + gundir.z*bulletpos.z);
						if (dp < 0) Bullet7->Visible = 0;

					}
				}
				else
				{
					GunMuzzleFlash->Visible = 0;
					Bullet1->Visible = 0;
					Bullet2->Visible = 0;
					Bullet3->Visible = 0;
					Bullet4->Visible = 0;
					Bullet5->Visible = 0;
					Bullet6->Visible = 0;
					Bullet7->Visible = 0;
				}

				// scanning laser 

				if (ScanningLaserState == 0)
				{
					ScanningLaser->Rotation.z += ScanningLaserSpeed;
					if (ScanningLaser->Rotation.z > 25)
						ScanningLaserState = 1;
				}

				if (ScanningLaserState == 1)
				{
					ScanningLaser->Rotation.z -= ScanningLaserSpeed;
					if (ScanningLaser->Rotation.z < -25)
						ScanningLaserState = 0;
				}

				// store previous values

				PrevTheta = LeftJetModel->Rotation.z;
				PrevPhi = RootModel->Rotation.y;
				PrevAlpha = RootModel->Rotation.z;

				// compute deltas

				dAlpha = PrevAlpha - Alpha;
				dPhi = PrevPhi - Phi;
				dTheta = PrevTheta - Theta;

			}

		public:

			enum class FSMEnum
			{
				NULLSTATE,
				PATROLLING,
				CHASING,
				ENDCHASE,
				RESUMEPATROLLING
			};

			// finite machine state

			FSMEnum							 FSMState;
			vml::geo3d::collisions::MTV	     Mtv;
			vml::overlays::TexturedTriangle	*ScanningLaser;

			// -------------------------------------------------------------------
			// getters
				
			vml::objects::Object3d					  *Get3DObject()			const { return Object; }
			vml::models::Model3d					  *GetRootModel()			const { return RootModel; }
			vml::models::Model3d					  *GetGunModel()			const { return GunModel; }
			vml::geo3d::collisions::EllipsoidCollider *GetFrontCollider()		const { return FrontCollider; }
	//		int										   GetPatrolState()			const { return PatrolState; }
	//		int										   GetDirectionState()		const { return Direction; }
	//		bool									   IsRightKeyPressed()		const { return RightKeyPressed; }
	//		bool									   IsLeftKeyPressed()		const { return LeftKeyPressed; }
	//		bool									   IsUpKeyPressed()			const { return UpKeyPressed; }
	//		bool									   IsDownKeyPressed()		const { return DownKeyPressed; }
	//		int										   GetPathState()			const { return PathState; }
	//		int										   GetTurningMode()			const { return TurningMode; }
			float									   GetSpeed()				const { return Speed; }
	//		bool									   IsMoving()				const { return SlowDown == 0; }
			int										   GetInitialTriStart()     const { return InitialPathTriStart; }
			int										   GetInitialTriEnd()	    const { return InitialPathTriEnd; }

			// -------------------------------------------------------------------

			void CreateObject(const std::string &gameprojectdir,const std::string &screenname)
			{
				Object = new vml::objects::Object3d(screenname);

				int rendermode = vml::models::Model3d::RENDER_SOLID;
				int lighttype = vml::shaders::GlShaderProgram::PBR_POINT_LIGHT;

				//		rendermode = vml::models::Model3d::RENDER_WIRE;

				RootModel = Object->AddModel("body",
											 "fa2040\\drone2\\body1.3df",
											 glm::vec3(0, 0, 0),
											 glm::vec3(0, 0, 0),
											 glm::vec3(1, 1, 1),
											 rendermode,
											 lighttype);

				LeftJetModel=Object->AddModel("leftjet",
											  "fa2040\\drone2\\leftjet1.3df",
											  glm::vec3(7.0f, -3.6f, 4.0f),
											  glm::vec3(0, 0, 0),
											  glm::vec3(1, 1, 1),
											  rendermode,
											  lighttype);

				RightJetModel= Object->AddModel("rightjet",
												"fa2040\\drone2\\rightjet1.3df",
												glm::vec3(7.0f, -3.6f, -4.0f),
												glm::vec3(0, 0, 0),
												glm::vec3(1, 1, 1),
												rendermode,
												lighttype);
 
				Object->AddModel("arm0",
								 "fa2040\\drone2\\arm0.3df",
								 glm::vec3(1.7f, -5.0f, 0),
								 glm::vec3(0, 0, 0),
								 glm::vec3(1, 1, 1),
								 rendermode,
								 lighttype);

				Object->AddModel("arm1",
								 "fa2040\\drone2\\arm1.3df",
								 glm::vec3(0.8, -2.6, 1.2f),
								 glm::vec3(0, 0, 0),
								 glm::vec3(1, 1, 1),
								 rendermode,
								 lighttype);

				Object->AddModel("gun0",
								 "fa2040\\drone2\\gun0.3df",
								 glm::vec3(-1.0, -4.8, -0.5),
								 glm::vec3(0, 0, 0),
								 glm::vec3(1, 1, 1),
								 rendermode,
								 lighttype);

				GunModel=Object->AddModel("gun1",
										  "fa2040\\drone2\\gun1.3df",
										  glm::vec3(-4.2, -0.5, 0),
										  glm::vec3(0, 0, 0),
										  glm::vec3(1, 1, 1),
										  rendermode,
										  lighttype);

				// attach each object to each other

				Object->Link("body", "leftjet");
				Object->Link("body", "rightjet");
				Object->Link("body", "arm0");
				Object->Link("arm0", "arm1");
				Object->Link("arm0", "gun0");
				Object->Link("gun0", "gun1");

				// finalize object

				Object->Finalize(glm::vec3(0, 0, 0), glm::vec3(0, 0, 0), glm::vec3(1, 1, 1));
				Object->Scale(1.5f*1.2f);
				//				Object->SetAABoundingBoxToTrue();
				Object->SetPosition(0, 10, 0);

				vml::ObjectManager->Add(Object);

				// set forces

				Object->Force.Magnitude   = 5.0f;
				Object->ForceRb.Magnitude = 0.6f;
				
				// add objet view frustum for AI

				Object->SetFrustumToTrue();

				// set body model parameters

				RootModel->SetPolarRotation();
				RootModel->SetAngles(-1, 0, 1);				// start with '2' orientation state for the controller
															// becasue drone if oriented towards the left of player
				LeftJetModel->UnlockAngles();
				RightJetModel->UnlockAngles();
				
				//  add colliders

				FrontCollider = Object->AddEllipsoidCollider(RootModel, glm::vec3(3, -6, 0), glm::vec3(40, 30, 40));

				// add overlays

				GunMuzzleFlash = new vml::overlays::TexturedQuadFan();
				GunMuzzleFlash->Create(2,"drone\\MuzzleFlashOverlay", "fa2040\\cleocopter\\muzzleflash5_0.png");
				GunMuzzleFlash->AttachModel(GunModel);
				GunMuzzleFlash->Scaling = glm::vec3(16, 16, 16);
				GunMuzzleFlash->Position = glm::vec3(-17.8f, 0.1f, 0.0f),
				GunMuzzleFlash->Rotation = glm::vec3(0, 0, 0);
				GunMuzzleFlash->Visible = 0;
				
				// add it to overlays manager

				vml::OverlaysManager->Add(GunMuzzleFlash);
				
				JetFlame1 = new vml::overlays::TexturedQuadFan();
				JetFlame1->Create(2,"drone\\JetFlame1", "fa2040\\cleocopter\\jetflame2_1.png");
				JetFlame1->AttachModel(LeftJetModel);
				JetFlame1->Scaling = glm::vec3(10, 5, 5);
				JetFlame1->Position = glm::vec3(10.3, 0, 0);
				JetFlame1->Rotation = glm::vec3(0, 0, 0);
				JetFlame1->Visible = 1;

				// add it to overlays manager

				vml::OverlaysManager->Add(JetFlame1);
				
				JetFlame2 = new vml::overlays::TexturedQuadFan();
				JetFlame2->Create(2,"drone\\JetFlame2", "fa2040\\cleocopter\\jetflame2_1.png");
				JetFlame2->AttachModel(RightJetModel);
				JetFlame2->Scaling = glm::vec3(10, 5, 5);
				JetFlame2->Position = glm::vec3(10.3, 0, 0);
				JetFlame2->Rotation = glm::vec3(0, 0, 0);
				JetFlame2->Visible = 1;
				
				// add it to overlays manager

				vml::OverlaysManager->Add(JetFlame2);
			
				// bullet

				float pos = -9.0f;
				float dist = 23.0f;

				Bullet1 = new vml::overlays::TexturedQuadFan();
				Bullet1->Create(2, "drone\\bullet1", "fa2040\\cleocopter\\bullet1.png");
				Bullet1->AttachModel(GunModel);
				Bullet1->Scaling = glm::vec3(10, 3, 3)*1.5f;
				Bullet1->Position = glm::vec3(pos, 0.3f, 0.0f);
				Bullet1->Rotation = glm::vec3(0, 0, 0);
				Bullet1->Visible = 1;

				// add it to overlays manager

				vml::OverlaysManager->Add(Bullet1);

				// bullet

				Bullet2 = new vml::overlays::TexturedQuadFan();
				Bullet2->Create(2, "drone\\bullet2", "fa2040\\cleocopter\\bullet1.png");
				Bullet2->AttachModel(GunModel);
				Bullet2->Scaling = glm::vec3(10, 3, 3)*1.5f;
				Bullet2->Position = glm::vec3(pos - dist, 0.3f, 0.0f);
				Bullet2->Rotation = glm::vec3(0, 0, 0);
				Bullet2->Visible = 1;

				// add it to overlays manager

				vml::OverlaysManager->Add(Bullet2);

				// bullet

				Bullet3 = new vml::overlays::TexturedQuadFan();
				Bullet3->Create(2, "drone\\bullet3", "fa2040\\cleocopter\\bullet1.png");
				Bullet3->AttachModel(GunModel);
				Bullet3->Scaling = glm::vec3(10, 3, 3)*1.5f;
				Bullet3->Position = glm::vec3(pos - dist * 2, 0.3f, 0.0f);
				Bullet3->Rotation = glm::vec3(0, 0, 0);
				Bullet3->Visible = 1;

				// add it to overlays manager

				vml::OverlaysManager->Add(Bullet3);

				// bullet

				Bullet4 = new vml::overlays::TexturedQuadFan();
				Bullet4->Create(2, "drone\\bullet4", "fa2040\\cleocopter\\bullet1.png");
				Bullet4->AttachModel(GunModel);
				Bullet4->Scaling = glm::vec3(10, 3, 3)*1.5f;
				Bullet4->Position = glm::vec3(pos - dist * 3, 0.3f, 0.0f);
				Bullet4->Rotation = glm::vec3(0, 0, 0);
				Bullet4->Visible = 1;

				// add it to overlays manager

				vml::OverlaysManager->Add(Bullet4);

				// bullet

				Bullet5 = new vml::overlays::TexturedQuadFan();
				Bullet5->Create(2, "drone\\bullet5", "fa2040\\cleocopter\\bullet1.png");
				Bullet5->AttachModel(GunModel);
				Bullet5->Scaling = glm::vec3(10, 3, 3)*1.5f;
				Bullet5->Position = glm::vec3(pos - dist * 4, 0.3f, 0.0f);
				Bullet5->Rotation = glm::vec3(0, 0, 0);
				Bullet5->Visible = 1;

				// add it to overlays manager

				vml::OverlaysManager->Add(Bullet5);

				// bullet

				Bullet6 = new vml::overlays::TexturedQuadFan();
				Bullet6->Create(2, "drone\\bullet6", "fa2040\\cleocopter\\bullet1.png");
				Bullet6->AttachModel(GunModel);
				Bullet6->Scaling = glm::vec3(10, 3, 3)*1.5f;
				Bullet6->Position = glm::vec3(pos - dist * 5, 0.3f, 0.0f);
				Bullet6->Rotation = glm::vec3(0, 0, 0);
				Bullet6->Visible = 1;

				// add it to overlays manager

				vml::OverlaysManager->Add(Bullet6);

				// bullet

				Bullet7 = new vml::overlays::TexturedQuadFan();
				Bullet7->Create(2, "drone\\bullet7", "fa2040\\cleocopter\\bullet1.png");
				Bullet7->AttachModel(GunModel);
				Bullet7->Scaling = glm::vec3(10, 3, 3)*1.5f;
				Bullet7->Position = glm::vec3(pos - dist * 6, 0.3f, 0.0f);
				Bullet7->Rotation = glm::vec3(0, 0, 0);
				Bullet7->Visible = 1;

				// add it to overlays manager

				vml::OverlaysManager->Add(Bullet7);

				// init drone frustum

				Object->Frustum.ZMax = 250.0f;
				Object->Frustum.Deg1 = 20 * vml::math::DEGTORAD;

				Bullet1->Visible = false;
				Bullet2->Visible = false;
				Bullet3->Visible = false;
				Bullet4->Visible = false;
				Bullet5->Visible = false;
				Bullet6->Visible = false;
				Bullet7->Visible = false;

				// bullet
				
				ScanningLaser = new vml::overlays::TexturedTriangle();
				ScanningLaser->Create("drone\\scanninglaser", "fa2040\\cleocopter\\laser4.png");
				ScanningLaser->AttachModel(RootModel);
				ScanningLaser->Scaling = glm::vec3(200, 1, 100);
				ScanningLaser->Position = glm::vec3(-108, -3.5, 0);
				ScanningLaser->Rotation = glm::vec3(0, 0, 0);
				ScanningLaser->Visible = 1;
				ScanningLaser->Pivot = glm::vec3(96, 0, 0);
				ScanningLaser->UsePivot = 1;

				// add it to overlays manager

				vml::OverlaysManager->Add(ScanningLaser);
				
			}

			// ------------------------------------------------------------------------------------
		
			void InitPath(const vml::octree::NavMesh *nv)
			{
				if (PatrolPath)
				{
					delete[] PatrolPath;
					PatrolPath = nullptr;
				}

				PathState       =  0;
				PathIndex       =  0;
				PathT           =  0.0f;
				PathTime        =  0.0f;

				MaxPatrolPathCount = nv->TriangleArray.size();

				PatrolPath = new glm::vec3[MaxPatrolPathCount];
				PatrolPathCount = 0;
				PatrolPathTriStart = -1;
				PatrolPathTriEnd = -1;

			}
			
			// ------------------------------------------------------------------------------------

			void ClonePath(const std::vector<glm::vec3> &path)
			{
				if (PatrolPath)
				{
					delete[] PatrolPath;
					PatrolPath = nullptr;
				}

				size_t n = path.size();

				PathState       =  0;
				PathIndex       =  0;
				PathT           =  0.0f;
				PathTime        =  0.0f;
			
				PatrolPathCount     =  0;
				PatrolPathTriStart  =  0;
				PatrolPathTriEnd    =  n-1;

				MaxPatrolPathCount = n;

				PatrolPath = new glm::vec3[MaxPatrolPathCount];

				PatrolPathCount = 0;

				for (size_t i = 0; i < n; ++i)
					PatrolPath[PatrolPathCount++] = path[i];

			}

			// ------------------------------------------------------------------------------------
			
			void ResetPathState()
			{
				PathState = 0;
				PathT     = 0.0f;
				PathTime  = 0.0f;
				PathIndex = 0;
				glm::vec3 &Velocity = Object->GetVelocity();
				Velocity = glm::vec3(0, 0, 0);
				RootModel->SetPosition(glm::vec3(PatrolPath[0].x, PatrolPath[0].y, PatrolPath[0].z));

				FirePressed             = false;
				PlayerHit				= false;
				GunMuzzleFlash->Visible = false;
				Bullet1->Visible        = false;
				Bullet2->Visible        = false;
				Bullet3->Visible        = false;
				Bullet4->Visible        = false;
				Bullet5->Visible        = false;
				Bullet6->Visible        = false;
				Bullet7->Visible        = false;
			}

			// ------------------------------------------------------------------------------------

			void FollowPath(vml::views::View* view,float deltatime, float zdepth)
			{
				glm::vec3 p;
				float dt;
				float l;

				glm::vec3 &Velocity = Object->GetVelocity();

				if (PathState == 0)
				{
					PathDir = PatrolPath[PathIndex + 1] - PatrolPath[PathIndex];
					
					p.x = PatrolPath[PathIndex].x + PathT * PathDir.x;
					p.y = PatrolPath[PathIndex].y + PathT * PathDir.y;
					p.z = PatrolPath[PathIndex].z + PathT * PathDir.z + zdepth;
					
					l = 1.0f / glm::length(PathDir);
					dt = Speed * l;
					PathT += dt;
					Velocity = dt * PathDir;

					PathDir.x *= l;
					PathDir.y *= l;
					PathDir.z *= l;

					Controller4(view,deltatime, PathDir);

					RootModel->SetPosition(p);

					if (PathT > 1.0f)
					{
						PathIndex++;

						PathT = 0.0f;

						if (PathIndex > PatrolPathCount - 2)
						{
							PathState = 1;
							PathIndex--;
						}
					}
				}

				if (PathState == 1)
				{
	
					PathDir = PatrolPath[PathIndex] - PatrolPath[PathIndex + 1];
					
					p.x = PatrolPath[PathIndex+1].x + PathT * PathDir.x;
					p.y = PatrolPath[PathIndex+1].y + PathT * PathDir.y;
					p.z = PatrolPath[PathIndex+1].z + PathT * PathDir.z + zdepth;
					
					l = 1.0f / glm::length(PathDir);
					dt = Speed * l;
					PathT += dt;
					Velocity = dt * PathDir;

					PathDir.x *= l;
					PathDir.y *= l;
					PathDir.z *= l;

					Controller4(view,deltatime, PathDir);

					RootModel->SetPosition(p);

					if (PathT > 1.0f)
					{
						PathIndex--;

						PathT = 0.0f;

						if (PathIndex < 0)
						{
							PathState = 0;
							PathIndex = 0;
						}

					}

				}

				// speed control

				SpeedControl(deltatime);

//				vml::os::Trace("%d\n", SlowDown);
			}

			// ------------------------------------------------------------------------------------

			bool FollowHemiPath(vml::views::View* view, float deltatime, float zdepth)
			{
				glm::vec3 p;
				float dt;
				float l;

				glm::vec3 &Velocity = Object->GetVelocity();

				if (PathState == 0)
				{
					PathDir = PatrolPath[PathIndex + 1] - PatrolPath[PathIndex];

					p.x = PatrolPath[PathIndex].x + PathT * PathDir.x;
					p.y = PatrolPath[PathIndex].y + PathT * PathDir.y;
					p.z = PatrolPath[PathIndex].z + PathT * PathDir.z + zdepth;

					l = 1.0f / glm::length(PathDir);
					dt = Speed * l;
					PathT += dt;
					Velocity = dt * PathDir;

					PathDir.x *= l;
					PathDir.y *= l;
					PathDir.z *= l;

					Controller4(view, deltatime, PathDir);

					RootModel->SetPosition(p);

					if (PathT > 1.0f)
					{
						PathIndex++;

						PathT = 0.0f;

						if (PathIndex > PatrolPathCount - 2)
						{
							PathState = 0;
							PathIndex--;
							return 1;
						}
					}
				}
								
				// speed control

				SpeedControl(deltatime);

				//				vml::os::Trace("%d\n", SlowDown);
			
				return 0;
			}

			// ------------------------------------------------------------------------------------

			void ChasePlayer(vml::views::View *view, fa2040::CleoCopter *player,float deltatime)
			{
			
		//		vml::DebugRender.DrawColliderEllipsoid(FrontCollider, view);

				const glm::vec3 &playerpos= player->GetRootModel()->GetPosition();
				float playerradius = player->GetRootModel()->GetRadius();

				PathDir = (playerpos - Object->GetPosition());

				float dv = glm::length(PathDir);

				// normalize pathdir

				PathDir *= 1 / dv; 

				// perform controlling animation

				Controller4(view,deltatime, PathDir);

				// vml::DebugRender.DrawSphere(Object->GetPosition(), AvoidSphereRadius, vml::colors::Gray, view);
				// vml::DebugRender.DrawLine(GunModel->GetTransformedPosition(),GunModel->GetTransformedPosition()- GunModel->GetRightVector()*100.0f,vml::colors::Yellow,vml::colors::Gray, view);

				// gun direction towards player
				
				AlignGunToPlayer(playerpos);

				// check if palyer is in the firing range

				FirePressed = 0;
				
				PlayerHit = 0;

			//	vml::os::Trace("%f\n", PathDir.z);

				// check if player is whithin firing range
				
				if (dv > 0 && dv < AvoidSphereRadius*2) 
				{
					glm::vec3 gunpos = GunModel->GetTransformedPosition();

					glm::vec3 gundir = gunpos - 5000.0f * GunModel->GetRightVector();

					if ( vml::geo3d::intersections::SphereVsRay(playerpos,playerradius, gunpos,gundir)==vml::geo3d::intersections::DO_INTERSECTS)
					{ 

						// only front and rotor collider ellipsoid are checked against ray

						float t1, t2;
						float s1, s2;
						glm::vec3 u1, u2;
						glm::vec3 v1, v2;
						vml::geo3d::collisions::EllipsoidCollider *nearestcollider;

						FirePressed = 1;

						nearestcollider = nullptr;

						NearestHitPoint = glm::vec3(0, 0, 0);

						// enlarge sliglthy ellipsoid ranges to better catch up player

						int coltest0 = vml::geo3d::intersections::EllipsoidVsRay(player->GetFrontCollider()->GetPosition(),
																				 player->GetFrontCollider()->GetRightVector(),
																				 player->GetFrontCollider()->GetUpVector(),
																				 player->GetFrontCollider()->GetForwardVector(),
																				 player->GetFrontCollider()->GetRadii(),
																				 gunpos,gundir,
																				 t1, t2,
																				 u1, u2);
						
						int coltest1 = vml::geo3d::intersections::EllipsoidVsRay(player->GetRotorCollider()->GetPosition(),
																				 player->GetRotorCollider()->GetRightVector(),
																				 player->GetRotorCollider()->GetUpVector(),
																				 player->GetRotorCollider()->GetForwardVector(),
																				 player->GetRotorCollider()->GetRadii(),
																				 gunpos, gundir,
																				 s1, s2,
																				 v1, v2);

					//	if (coltest0 == vml::geo3d::intersections::DO_INTERSECTS)
					//	{
							//	vml::DebugRender.DrawPoint(u1, vml::colors::Green, view);
							//	vml::DebugRender.DrawColliderEllipsoid(player->GetFrontCollider(), view);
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
				
						//	vml::DebugRender.DrawSphere(playerpos, playerradius * 2, vml::colors::Yellow, view);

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
						
							if ( s1 > 0)
							{
								nearestcollider = player->GetRotorCollider();
								NearestHitPoint = v1;
							}
						}

						if (nearestcollider)
						{
					//		vml::DebugRender.DrawColliderEllipsoid(nearestcollider, view);
					//		vml::DebugRender.DrawPoint(NearestHitPoint, vml::colors::Green, view);
							PlayerHit = 1;
						}
					}
				}

				// engage player

				if (dv - AvoidSphereRadius*1.5 > 0)
				{
					RootModel->Move((PathDir)* Speed);
				}
				else
				{

					// levelling to players' height

					if (PathDir.y >  0) RootModel->MoveY( 0.05f*Speed);
					if (PathDir.y <  0) RootModel->MoveY(-0.05f*Speed);

					// jets are in hovering position

					float dr = PitchLimit * 0.005f;

					LeftJetModel->Rotation.z -= dr;
					RightJetModel->Rotation.z -= dr;

					/*
					// avoid player

					if (dv < AvoidSphereRadius*0.5f)
					{

						float p = dv - AvoidSphereRadius * 0.5f;

						float pt = (0.8f*p + 0.01f*p*p);

						//	float pt = p*0.5f;
									
						RootModel->MoveZ(pt*Speed);

					}
					*/
				}

				// speed control

				SpeedControl(deltatime);
			}

			// -------------------------------------------------------------
			
			void AvoidSphere(const glm::vec3 &s, float dist, int steer)
			{
				float p = glm::length(s - Object->GetPosition()) - AvoidSphereRadius * 0.5f;
			
				if (p < 0)
				{
					RootModel->MoveZ(dist*p);
				}
			}
		
			// ------------------------------------------------------------------------------------

			void HitAnim(const glm::vec3& impactpoint)
			{
				if (HitAnimState == 0)
				{

					float sign = ((double)rand() / (RAND_MAX)) + 1;
					RootModel->Rotation.x +=sign* 0.025f*sin(15 * HitAnimCounter*vml::math::DEGTORAD);
		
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
					
						vml::TexturedSparkEmitter->AddSphereEmitter(24, SparkSize / 2, 10, 5, impactpoint, 2.0, RootModel->GetRightVector(), Elongazion);
					}

				}
			}

			// -------------------------------------------------------------------

			void ResetGun()
			{
				float angle = GunModel->GetAngles().z*vml::math::RADTODEG;
				float rspeed = 0.1f;

				if (angle > 0)
				{
					angle -= rspeed;
					if (angle < -24) angle = -24;
					GunModel->SetRollAngle(angle);
				}
				else
				{
					angle += rspeed;
					if (angle > 24) angle = 24;
					GunModel->SetRollAngle(angle);
				}
			}

			// -------------------------------------------------------------------
		
			void TurnScanningLaserOff()
			{
				if (ScanningLaser->Scaling.z > 0)
				{
					ScanningLaser->Scaling.z -= 0.1f;
					if (ScanningLaser->Scaling.z < 0)
					{
						ScanningLaser->Scaling.z = 0;
						ScanningLaser->Visible = false;
					}
				}
			}

			void TurnScanningLaserOn()
			{
				if (ScanningLaser->Scaling.z < 100)
				{
					ScanningLaser->Visible = true;
					ScanningLaser->Scaling.z += 0.1f;
					if ( ScanningLaser->Scaling.z>100)
						ScanningLaser->Scaling.z = 100;
				}
			}
			
			// -------------------------------------------------------------------

			void NormalSpeed()
			{
				Speed = LastSpeed;
				FlameRotationSpeed = NormalFlameRotationSpeed;
				JetFlame1->Scaling = glm::vec3(10, 5, 5);
				JetFlame2->Scaling = glm::vec3(10, 5, 5);
				JetFlame1->Position = glm::vec3(10.3, 0, 0);
				JetFlame2->Position = glm::vec3(10.3, 0, 0);
			}

			// -------------------------------------------------------------

			void StopMotion()
			{
				if (SlowDown==0)
				{
					SlowDown = 1;
				}

				if (SlowDown == 4)
				{
					NormalSpeed();
					SlowDown = 1;
				}
			}

			// -------------------------------------------------------------

			void ResumeMotion()
			{
				if (SlowDown == 2)
				{
					SlowDown = 3;
				}
				
				if (SlowDown == 4)
				{
					NormalSpeed();
					SlowDown = 0;
				}
			}

			// -------------------------------------------------------------

			void SpeedBoost()
			{
				// allow boost only when drone is moving

				if ( SlowDown==0)
					SlowDown = 4;
			}

			// -------------------------------------------------------------
			
			void SetSpeed(float speed)
			{
				Speed = speed;
			}

			// -------------------------------------------------------------

			unsigned int ComputePatrolPath(vml::octree::NavMesh *nv,int startnode, int endnode)
			{
				PatrolPathTriStart = startnode;
				PatrolPathTriEnd = endnode;
				return nv->ComputePath3(startnode, endnode, 
					                    PatrolPath, PatrolPathCount,
					                    false,glm::vec3(-FLT_MAX,-FLT_MAX,-FLT_MAX));
			}
		
			// -------------------------------------------------------------

			unsigned int ComputePatrolPath(vml::octree::NavMesh *nv, int startnode, int endnode,const glm::vec3& startpos)
			{
				PatrolPathTriStart = startnode;
				PatrolPathTriEnd = endnode;
				return nv->ComputePath3(startnode, endnode,
										PatrolPath, PatrolPathCount,
										true, startpos);
			}

			// -------------------------------------------------------------

			bool SetInitialPatrolPath(vml::octree::NavMesh *nv, int startnode, int endnode)
			{
				InitialPathTriStart = startnode;
				InitialPathTriEnd = endnode;
				PatrolPathTriStart = startnode;
				PatrolPathTriEnd = endnode;
				FSMState = FSMEnum::PATROLLING;
				ScanningLaser->Visible = true;
				return nv->ComputePath3(startnode, endnode,
										PatrolPath, PatrolPathCount,
										false, glm::vec3(-FLT_MAX, -FLT_MAX, -FLT_MAX));
			}

			// -------------------------------------------------------------

			size_t GetPathCount() const 
			{
				return PatrolPathCount; 
			}
			
			// -------------------------------------------------------------

			const glm::vec3 *GetPath() const
			{
				return PatrolPath;
			}

			// -------------------------------------------------------------

			bool IsObjectInFrustum(const vml::objects::Object3d *object)
			{
				if (Object->Frustum.TestSphere(object->GetPosition(), object->GetRadius()))
					return true;
				return false;
			}

			float GetAvoidSphereRadius() const
			{
				return AvoidSphereRadius;
			}

			// ---------------------------------------------------------------
			// 
			
			std::string GetStateString()
			{
				switch (FSMState)
				{
					case FSMEnum::NULLSTATE			: return "NullState";		    break;
					case FSMEnum::PATROLLING		: return "Patrolling";		    break;
					case FSMEnum::CHASING		    : return "Chasing";			    break;
					case FSMEnum::ENDCHASE		    : return "End of Chasing";		break;
					case FSMEnum::RESUMEPATROLLING	: return "Resume Patrolling";   break;
					default							: return "NoString";		    break;
				}
			}

			void SetState(const FSMEnum state)
			{
				FSMState = state;
			}

			FSMEnum GetState() const
			{
				return FSMState;
			}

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
			
			// ---------------------------------------------------------------
			// 

			void DrawPatrolPath(vml::views::View *view, float zdepth)
			{
				for (int i = 0; i < PatrolPathCount - 1; ++i)
				{
					glm::vec3 a = PatrolPath[i];
					glm::vec3 b = PatrolPath[i + 1];
					a.z += zdepth;
					b.z += zdepth;
					vml::DebugRender.DrawLine(view,a, b, vml::colors::Blue, vml::colors::Blue, false);
				}
			}

			// ---------------------------------------------------
			// ctor / dtor

			Drone()
			{

				// flight control

				TurnSpeed				  =  0.05f;
				PitchLimit				  =  vml::math::DEGTORAD*60.0f;
				Damping					  =  1.5f;
				Speed					  =  0.04f;
				SpeedBoostFactor		  =  3;
				NormalFlameRotationSpeed  =  0.5f;
				AvoidSphereRadius		  =  60;
				FSMState				  =  FSMEnum::NULLSTATE;
				SpeedExpSlowDown		  =  1.0f / 0.125f;
				BulletCutOffDist		  = -173;
				ScanningLaserSpeed		  =  0.025f;
				HitAnimIterations		  =  100;
				Elongazion				  =  15;
				GiveUpDistance			  =  50000000;

				// sparks

				SparkSize				  =  1;
				SparkPoints				  =  24;
				SparkSpeed				  =  15;
				SparkSpeedDeviation		  =  6;
				SparkLifeSpan			  =  2.88;

				// internal

				Alpha                    =  0;
				Phi                      =  0;
				Theta                    =  0;
				PrevAlpha                =  0;
				PrevPhi                  =  0;
				PrevTheta                =  0;
				dAlpha                   =  0;
				dPhi                     =  0;
				dTheta                   =  0;
				K                        =  0;
				AlphaLimit               =  0;
				AccY                     =  0;
				Direction                =  0;
				Object                   =  nullptr;
				RootModel                =  nullptr;
				GunModel                 =  nullptr;
				FrontCollider            =  nullptr;
				LeftJetModel             =  nullptr;
				RightJetModel            =  nullptr;
				GunMuzzleFlash           =  nullptr;
				JetFlame1			     =  nullptr;
				JetFlame2			     =  nullptr;
				Bullet1				     =  nullptr;
				Bullet2				     =  nullptr;
				Bullet3				     =  nullptr;
				Bullet4				     =  nullptr;
				Bullet5				     =  nullptr;
				Bullet6				     =  nullptr;
				Bullet7				     =  nullptr;
				ScanningLaser			 =  nullptr;
				ScanningLaserState		 =  0;
				UpKeyPressed             =  false;
				DownKeyPressed           =  false;
				LeftKeyPressed           =  false;
				RightKeyPressed          =  false;
				FirePressed              =  false;
				PlayerHit			     =  false;
				TurningMode		         =  0;
				PathState		         =  0;
				PathIndex		         =  0;
				PathT			         =  0;
				PathTime		         =  0;
				LastSpeed		         =  Speed;	
				FlameRotationSpeed       =  NormalFlameRotationSpeed;
				SlowDown		         =  0;
				MaxPatrolPathCount       =  0;
				PatrolState			     =  0;
				PatrolPathCount		     =  0;
				PatrolPath			     =  nullptr;
				PatrolPathTriStart	     = -1;
				PatrolPathTriEnd         = -1;
				InitialPathTriStart		 = -1;
				InitialPathTriEnd		 = -1;
				HitAnimState			 =  false;
				HitAnimCounter			 =  0;
				HitJerk					 =  0;
			}

			~Drone()
			{

				if (PatrolPath)
				{
					delete[] PatrolPath;
					PatrolPath = nullptr;
				}

			}

	};

}
