#pragma once

namespace fa2040
{

	//////////////////////////////////////////////////////////////////
	// player helicopter

	class CleoCopter
	{

		private:

			static const unsigned int STACKSIZE = 8;		// maximum of 8 scientist at time

			// private data
			// contorl system

			float	  Alpha;
			float	  Phi;
			float	  Theta;
			float	  PrevAlpha;
			float	  PrevPhi;
			float	  PrevTheta;
			float	  dAlpha;
			float	  dPhi;
			float	  dTheta;
			float	  K;
			float	  TurnSpeed;
			float	  ClimbSpeed;
			float	  PitchLimit;
			float	  AlphaLimit;
			float	  AccY;
			float	  Damping;
			glm::vec3 DirectionVector;
			float	  BladeAcc;
			float	  BladeAngularSpeed;
			float	  MinimumDamageSpeed;
			float	  CruiseForceMagnitude;
			float	  BoostForceMagnitude;
			float	  JetFlameCounter;

			// dfa states

			int		  State;
			int		  DirectionState;
			int		  LastHorzDirectionState;
			int		  LastVertDirectionState;
			int		  BumpFlag;
			int		  LandingGearState;

			// constorl ssytem states

			bool	  Collective;
			bool	  KeyDown;
			bool	  Landed;
			bool	  ShuttingDown;
			bool	  RecoverFromShutOff;
			bool	  Refuelled;
			bool	  Replenished;

			// hit animation

			bool	  HitAnimState;
			int		  HitAnimCounter;
			int		  HitAnimIterations;
			bool	  Hit;
			
			// object components

			vml::models::Model3d   *RootModel;
			vml::models::Model3d   *LandingGearModel;
			vml::models::Model3d   *RotorModel;
			vml::models::Model3d   *MissileModel[16];
			vml::models::Model3d   *TailBladeModel;
			vml::models::Model3d   *BladeModel;
			vml::models::Model3d   *RadarModel;
			vml::models::Model3d   *OpticsModel;
			vml::models::Model3d   *GunModel;
			vml::models::Model3d   *WindShieldModel0;
			vml::models::Model3d   *WindShieldModel1;
			vml::models::Model3d   *LeftJetModel;
			vml::models::Model3d   *RightJetModel;
			vml::models::Model3d   *GunSupportModel;
			vml::models::Model3d   *MissileSupportModel;
			vml::models::Model3d   *CircleModel;
			vml::objects::Object3d *Object;

			// collidesrs

			vml::geo3d::collisions::EllipsoidCollider *RotorCollider;
			vml::geo3d::collisions::EllipsoidCollider *LandingGearCollider;
			vml::geo3d::collisions::EllipsoidCollider *FrontCollider;
			
			// key states

			bool UpKeyPressed;
			bool DownKeyPressed;
			bool LeftKeyPressed;
			bool RightKeyPressed;
			bool LandingGearPressed;
			bool FirePressed;
			bool LeftShiftPressed;
			bool RightShiftPressed;
			bool TabPressed;
			bool LeftCtrlPressed;
			bool RightCtrlPressed;

			// sparks

			float SparkSize;
			float SparkPoints;
			float SparkSpeed;
			float SparkPointSize;
			float SparkSpeedDeviation;
			float SparkLifeSpan;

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
			vml::overlays::TexturedQuad	    *Blades;

			// missiles

			vml::objects::Object3d		   *Missiles[16];
			glm::vec3						MissileDirection[16];
			glm::vec3						MissileTransformedPosition[16];
			glm::vec3						MissileInitialPosition[16];
			float						   *ParentMatrix;
			float						   *ChildMatrix;
			float						    InvParentScale[3];
			float						    ChildScale[3];
			glm::mat4					    UndislocatedParentMatrix;
			size_t							MissilesFiredCount;
			float							MissilesTime[16];
			float							MissileSpeed;
			vml::overlays::TexturedQuadFan *MissileFlame[16];
			fa2040::BillboardedSmoke	   *SmokeTrails[16];
			std::clock_t				    MissileClockStart[16];
			unsigned char					MissileDead[16];

			vml::objects::Object3d	   *Shards[4];
		//	glm::mat4					ShardMatrix[4];
		//	glm::vec3					ShardInitialPosition[4];
		//	glm::vec3					ShardDirection[4];
		//	glm::vec3					ShardAngularSpeed[4];
		//	float						ShardTime[4];
		//	size_t						ShardsFiredCount;
		//	float						ShardSpeed;

		public:

			// ------------------------------------------------------------------------------------
			// thes missiles are object which are created along the missiles attached to the copter
			// when a missile is fired, the corresponding model in the copter is set to invisible and the corresponding
			// missile objet is set to true to follow hte current trajectory obtained buy the 
			// copter vector direction

			void CreateMissilesObject()
			{
				int rendermode = vml::models::Model3d::RENDER_SOLID;
				int lighttype = vml::shaders::GlShaderProgram::PBR_POINT_LIGHT;

				// first group

				// first missile

				Missiles[0] = new vml::objects::Object3d(Object->GetScreenName() + "copter_missile_0");

				Missiles[0]->AddModel("base", "fa2040\\cleocopter\\missile1.3df",
										glm::vec3(0, 0, 0),
										glm::vec3(0, 0, 0),
										glm::vec3(1, 1, 1),
										rendermode,
										lighttype);

				Missiles[0]->Finalize(glm::vec3(0.57f, -0.92f - 0.1, 4.39f + 0.85), glm::vec3(0, 0, 0), glm::vec3(1, 1, 1));

				Missiles[0]->GetRootModel()->SetCustomRotation();

				vml::ObjectManager->Add(Missiles[0]);

				// second missile

				Missiles[1] = new vml::objects::Object3d(Object->GetScreenName() + "copter_missile_1");

				Missiles[1]->AddModel("base", "fa2040\\cleocopter\\missile1.3df",
										glm::vec3(0, 0, 0),
										glm::vec3(0, 0, 0),
										glm::vec3(1, 1, 1),
										rendermode,
										lighttype);

				Missiles[1]->Finalize(glm::vec3(0.57f, -0.92f - 0.1, 3.97f + 0.85), glm::vec3(0, 0, 0), glm::vec3(1, 1, 1));

				Missiles[1]->GetRootModel()->SetCustomRotation();

				vml::ObjectManager->Add(Missiles[1]);

				// third missile

				Missiles[2] = new vml::objects::Object3d(Object->GetScreenName() + "copter_missile_2");

				Missiles[2]->AddModel("base", "fa2040\\cleocopter\\missile1.3df",
										glm::vec3(0, 0, 0),
										glm::vec3(0, 0, 0),
										glm::vec3(1, 1, 1),
										rendermode,
										lighttype);

				Missiles[2]->Finalize(glm::vec3(0.57f, -0.4f - 0.1, 4.44f + 0.85), glm::vec3(0, 0, 0), glm::vec3(1, 1, 1));

				Missiles[2]->GetRootModel()->SetCustomRotation();

				vml::ObjectManager->Add(Missiles[2]);

				// forth missile

				Missiles[3] = new vml::objects::Object3d(Object->GetScreenName() + "copter_missile_3");

				Missiles[3]->AddModel("base", "fa2040\\cleocopter\\missile1.3df",
										glm::vec3(0, 0, 0),
										glm::vec3(0, 0, 0),
										glm::vec3(1, 1, 1),
										rendermode,
										lighttype);

				Missiles[3]->Finalize(glm::vec3(0.57f, -0.4f - 0.1, 3.92f + 0.85), glm::vec3(0, 0, 0), glm::vec3(1, 1, 1));

				Missiles[3]->GetRootModel()->SetCustomRotation();

				vml::ObjectManager->Add(Missiles[3]);

				// second group

				// first shard

				Missiles[4] = new vml::objects::Object3d(Object->GetScreenName() + "copter_missile_4");

				Missiles[4]->AddModel("base", "fa2040\\cleocopter\\missile1.3df",
										glm::vec3(0, 0, 0),
										glm::vec3(0, 0, 0),
										glm::vec3(1, 1, 1),
										rendermode,
										lighttype);

				Missiles[4]->Finalize(glm::vec3(-1.14f, -0.47f, 2.77f + 0.5), glm::vec3(0, 0, 0), glm::vec3(1, 1, 1));

				Missiles[4]->GetRootModel()->SetCustomRotation();

				vml::ObjectManager->Add(Missiles[4]);

				// second missile

				Missiles[5] = new vml::objects::Object3d(Object->GetScreenName() + "copter_missile_5");

				Missiles[5]->AddModel("base", "fa2040\\cleocopter\\missile1.3df",
										glm::vec3(0, 0, 0),
										glm::vec3(0, 0, 0),
										glm::vec3(1, 1, 1),
										rendermode,
										lighttype);

				Missiles[5]->Finalize(glm::vec3(-1.14f, -0.47f, 2.35f + 0.5), glm::vec3(0, 0, 0), glm::vec3(1, 1, 1));

				Missiles[5]->GetRootModel()->SetCustomRotation();

				vml::ObjectManager->Add(Missiles[5]);

				// third missile

				Missiles[6] = new vml::objects::Object3d(Object->GetScreenName() + "copter_missile_6");

				Missiles[6]->AddModel("base", "fa2040\\cleocopter\\missile1.3df",
										glm::vec3(0, 0, 0),
										glm::vec3(0, 0, 0),
										glm::vec3(1, 1, 1),
										rendermode,
										lighttype);

				Missiles[6]->Finalize(glm::vec3(-1.14f, 0.05f, 2.82f + 0.5), glm::vec3(0, 0, 0), glm::vec3(1, 1, 1));

				Missiles[6]->GetRootModel()->SetCustomRotation();

				vml::ObjectManager->Add(Missiles[6]);

				// forth missile

				Missiles[7] = new vml::objects::Object3d(Object->GetScreenName() + "copter_missile_7");

				Missiles[7]->AddModel("base", "fa2040\\cleocopter\\missile1.3df",
										glm::vec3(0, 0, 0),
										glm::vec3(0, 0, 0),
										glm::vec3(1, 1, 1),
										rendermode,
										lighttype);

				Missiles[7]->Finalize(glm::vec3(-1.14f, 0.05f, 2.3f + 0.5), glm::vec3(0, 0, 0), glm::vec3(1, 1, 1));

				Missiles[7]->GetRootModel()->SetCustomRotation();

				vml::ObjectManager->Add(Missiles[7]);

				// third group

				// first missile

				Missiles[8] = new vml::objects::Object3d(Object->GetScreenName() + "copter_missile_8");

				Missiles[8]->AddModel("base", "fa2040\\cleocopter\\missile1.3df",
										glm::vec3(0, 0, 0),
										glm::vec3(0, 0, 0),
										glm::vec3(1, 1, 1),
										rendermode,
										lighttype);

				Missiles[8]->Finalize(glm::vec3(-1.14f, -0.47f, -2.37f - 0.5), glm::vec3(0, 0, 0), glm::vec3(1, 1, 1));

				Missiles[8]->GetRootModel()->SetCustomRotation();

				vml::ObjectManager->Add(Missiles[8]);

				// second missile

				Missiles[9] = new vml::objects::Object3d(Object->GetScreenName() + "copter_missile_9");

				Missiles[9]->AddModel("base", "fa2040\\cleocopter\\missile1.3df",
										glm::vec3(0, 0, 0),
										glm::vec3(0, 0, 0),
										glm::vec3(1, 1, 1),
										rendermode,
										lighttype);

				Missiles[9]->Finalize(glm::vec3(-1.14f, -0.47f, -2.79f - 0.5), glm::vec3(0, 0, 0), glm::vec3(1, 1, 1));

				Missiles[9]->GetRootModel()->SetCustomRotation();

				vml::ObjectManager->Add(Missiles[9]);

				// thirdmissile

				Missiles[10] = new vml::objects::Object3d(Object->GetScreenName() + "copter_missile_10");

				Missiles[10]->AddModel("base", "fa2040\\cleocopter\\missile1.3df",
										glm::vec3(0, 0, 0),
										glm::vec3(0, 0, 0),
										glm::vec3(1, 1, 1),
										rendermode,
										lighttype);

				Missiles[10]->Finalize(glm::vec3(-1.14f, 0.05f, -2.32f - 0.5), glm::vec3(0, 0, 0), glm::vec3(1, 1, 1));

				Missiles[10]->GetRootModel()->SetCustomRotation();

				vml::ObjectManager->Add(Missiles[10]);

				// forth missile

				Missiles[11] = new vml::objects::Object3d(Object->GetScreenName() + "copter_missile_11");

				Missiles[11]->AddModel("base", "fa2040\\cleocopter\\missile1.3df",
										glm::vec3(0, 0, 0),
										glm::vec3(0, 0, 0),
										glm::vec3(1, 1, 1),
										rendermode,
										lighttype);

				Missiles[11]->Finalize(glm::vec3(-1.14f, 0.05f, -2.84f - 0.5), glm::vec3(0, 0, 0), glm::vec3(1, 1, 1));

				Missiles[11]->GetRootModel()->SetCustomRotation();

				vml::ObjectManager->Add(Missiles[11]);

				// forth group

				// first missile

				Missiles[12] = new vml::objects::Object3d(Object->GetScreenName() + "copter_missile_12");

				Missiles[12]->AddModel("base", "fa2040\\cleocopter\\missile1.3df",
										glm::vec3(0, 0, 0),
										glm::vec3(0, 0, 0),
										glm::vec3(1, 1, 1),
										rendermode,
										lighttype);

				Missiles[12]->Finalize(glm::vec3(0.57f, -0.92f - 0.1, -3.979994f - 0.85), glm::vec3(0, 0, 0), glm::vec3(1, 1, 1));

				Missiles[12]->GetRootModel()->SetCustomRotation();

				vml::ObjectManager->Add(Missiles[12]);

				// second missile

				Missiles[13] = new vml::objects::Object3d(Object->GetScreenName() + "copter_missile_13");

				Missiles[13]->AddModel("base", "fa2040\\cleocopter\\missile1.3df",
										glm::vec3(0, 0, 0),
										glm::vec3(0, 0, 0),
										glm::vec3(1, 1, 1),
										rendermode,
										lighttype);

				Missiles[13]->Finalize(glm::vec3(0.57f, -0.92f - 0.1, -4.399993f - 0.85), glm::vec3(0, 0, 0), glm::vec3(1, 1, 1));

				Missiles[13]->GetRootModel()->SetCustomRotation();

				vml::ObjectManager->Add(Missiles[13]);

				// third missile

				Missiles[14] = new vml::objects::Object3d(Object->GetScreenName() + "copter_missile_14");

				Missiles[14]->AddModel("base", "fa2040\\cleocopter\\missile1.3df",
										glm::vec3(0, 0, 0),
										glm::vec3(0, 0, 0),
										glm::vec3(1, 1, 1),
										rendermode,
										lighttype);

				Missiles[14]->Finalize(glm::vec3(0.57f, -0.4f - 0.1, -3.929995f - 0.85), glm::vec3(0, 0, 0), glm::vec3(1, 1, 1));

				Missiles[14]->GetRootModel()->SetCustomRotation();

				vml::ObjectManager->Add(Missiles[14]);

				// forth missile

				Missiles[15] = new vml::objects::Object3d(Object->GetScreenName() + "copter_missile_15");

				Missiles[15]->AddModel("base", "fa2040\\cleocopter\\missile1.3df",
										glm::vec3(0, 0, 0),
										glm::vec3(0, 0, 0),
										glm::vec3(1, 1, 1),
										rendermode,
										lighttype);

				Missiles[15]->Finalize(glm::vec3(0.57f, -0.4f - 0.1, -4.449992f - 0.85), glm::vec3(0, 0, 0), glm::vec3(1, 1, 1));

				Missiles[15]->GetRootModel()->SetCustomRotation();

				vml::ObjectManager->Add(Missiles[15]);
				
				// add missile overlay

				for (size_t i = 0; i < 16; ++i)
				{

					MissileFlame[i] = new vml::overlays::TexturedQuadFan();
					MissileFlame[i]->Create(2, "cleocopter\\MissileFlame1Overlay", "fa2040\\cleocopter\\muzzleflash1.png");
					MissileFlame[i]->AttachModel(Missiles[i]->GetRootModel());
					MissileFlame[i]->Scaling = glm::vec3(7.5, 1.5, 1)*2.0f;
					MissileFlame[i]->Position = glm::vec3(5.4, 0, 0)*1.5f;
					MissileFlame[i]->Rotation = glm::vec3(0, 0, 180);
					MissileFlame[i]->Visible = 0;

					// add it to overlays manager

					vml::OverlaysManager->Add(MissileFlame[i]);
				}

				// save original positions

				for (size_t i = 0; i < 16; ++i)
					MissileInitialPosition[i] = Missiles[i]->GetPosition();

				for (size_t i = 0; i < 16; ++i)
					Missiles[i]->GetRootModel()->SetInvisibleToTrue();

				for (size_t i = 0; i < 16; ++i)
					MissileClockStart[i] = std::clock();

				for (size_t i = 0; i < 16; ++i)
					MissileDead[i] = 0;

				for (size_t i = 0; i < 16; ++i)
					CreateMissilesTrail(i);

				MissilesFiredCount = 0;

			}

			// ------------------------------------------------------------------------------------

			void CreateMissilesTrail(int i)
			{
				SmokeTrails[i]					  = new fa2040::BillboardedSmoke();
				SmokeTrails[i]->Init("fa2040\\cleocopter\\smoke31.png");
				SmokeTrails[i]->Opaque			  = 1;
				SmokeTrails[i]->DisableDepth	  = 0;
				SmokeTrails[i]->DoRotate		  = 1;
				SmokeTrails[i]->Fade			  = 1;
				SmokeTrails[i]->Speed			  = 10000;
				SmokeTrails[i]->Omega			  = 15000;
				SmokeTrails[i]->Position		  = glm::vec3(0, 0, 0);
				SmokeTrails[i]->VelocityDirection = glm::vec3(0, 1, 0);
				SmokeTrails[i]->Accelleration	  = glm::vec3(0, 0, 0);
				SmokeTrails[i]->SpawnTimeInterval = 0.0005;
				SmokeTrails[i]->LifeSpan		  = 0.02;
				SmokeTrails[i]->StartQuadSize	  = 1;
				SmokeTrails[i]->EndQuadSize		  = 8;

				MissileSpeed = 100000*0.0006;
			}
			
			// -------------------------------------------------------------------------------------

			void FireMissile()
			{
				if (MissilesFiredCount < 16)
				{
					SmokeTrails[MissilesFiredCount]->ForceFlameOn();
					SmokeTrails[MissilesFiredCount]->VelocityDirection = -MissileDirection[MissilesFiredCount];
					MissileFlame[MissilesFiredCount]->Visible = 1;
					MissileModel[MissilesFiredCount]->SetInvisibleToTrue();
					Missiles[MissilesFiredCount]->GetRootModel()->SetInvisibleToFalse();
					MissileClockStart[MissilesFiredCount] = std::clock();
					MissilesFiredCount++;
				}
				else
				{
					// all missiles have been fired
				}
			}
			
			// -------------------------------------------------------------------------------------

			bool AreAnyOfMissilesFired() const
			{
				return MissilesFiredCount > 0;
			}

			// -------------------------------------------------------------------------------------

			int GetFiredMissilesCount() const
			{
				return MissilesFiredCount;
			}

			// -------------------------------------------------------------------------------------

			vml::objects::Object3d *GetMissile(int i)
			{
				return Missiles[i];
			}

			// -------------------------------------------------------------------------------------

			void ResetMissiles()
			{
				MissilesFiredCount = 0;
				for (size_t i = 0; i < 16; ++i) MissilesTime[i] = 0;
				for (size_t i = 0; i < 16; ++i) Missiles[i]->GetRootModel()->SetInvisibleToTrue();
				for (size_t i = 0; i < 16; ++i) MissileModel[i]->SetInvisibleToFalse();
				for (size_t i = 0; i < 16; ++i) MissileFlame[i]->Visible = 0;
				for (size_t i = 0; i < 16; ++i)	MissileClockStart[i] = std::clock();
				for (size_t i = 0; i < 16; ++i)	MissileDead[i] = 0;
				for (size_t i = 0; i < 16; ++i) SmokeTrails[i]->ForceFlameOff();
			}

			// -------------------------------------------------------------------------------------

			void DrawMissileTrails(vml::views::View *view,float dt)
			{
				for (size_t i = 0; i < MissilesFiredCount; ++i)
				{
					SmokeTrails[i]->Position = Missiles[i]->GetRootModel()->GetTransformedPosition() + 4.0f*SmokeTrails[i]->VelocityDirection;
					SmokeTrails[i]->Update(dt);
					SmokeTrails[i]->Draw(view);

					if ( MissileDead[i] )
					{
						SmokeTrails[i]->Extinguish();
						MissileFlame[i]->Visible = 0;
						Missiles[i]->GetRootModel()->SetInvisibleToTrue();
					}

				}

				for (size_t i = 0; i < MissilesFiredCount; ++i)
				{
					if (MissileDead[i])
					{
						vml::DebugRender.DrawAABBox(view, Missiles[i]->GetRootModel(), vml::colors::Green);
					}
				}

			}

			// -------------------------------------------------------------------------------------

			void MissileController(vml::views::View *view)
			{
				// rescale parent matrix , this is necessary
				// becasue of child-parent matrix multiplication
				// actually this performs a multiplicatiuon 
				// between the parent model matrix and the
				// inverse of its own scaling matrix

				// cache scaling factors

				InvParentScale[0] = 1.0f / MissileSupportModel->GetScaling().x;
				InvParentScale[1] = 1.0f / MissileSupportModel->GetScaling().y;
				InvParentScale[2] = 1.0f / MissileSupportModel->GetScaling().z;

				// get parent matrix pointer

				ParentMatrix = glm::value_ptr(MissileSupportModel->M);

				// restore original missile positons

				for (size_t i = MissilesFiredCount; i < 16; ++i)
				{
					Missiles[i]->SetPosition(MissileInitialPosition[i]);
				}

				// transform misisles positions

				for (size_t i = MissilesFiredCount; i < 16; ++i)
				{

					vml::models::Model3d *model = Missiles[i]->GetRootModel();

					ChildScale[0] = model->GetScaling().x*InvParentScale[0];
					ChildScale[1] = model->GetScaling().y*InvParentScale[1];
					ChildScale[2] = model->GetScaling().z*InvParentScale[2];

					ChildMatrix = glm::value_ptr(model->M);

					ChildMatrix[ 0] = ParentMatrix[ 0] * ChildScale[0];
					ChildMatrix[ 1] = ParentMatrix[ 1] * ChildScale[0];
					ChildMatrix[ 2] = ParentMatrix[ 2] * ChildScale[0];
					ChildMatrix[ 3] = ParentMatrix[ 3];
					ChildMatrix[ 4] = ParentMatrix[ 4] * ChildScale[1];
					ChildMatrix[ 5] = ParentMatrix[ 5] * ChildScale[1];
					ChildMatrix[ 6] = ParentMatrix[ 6] * ChildScale[1];
					ChildMatrix[ 7] = ParentMatrix[ 7];
					ChildMatrix[ 8] = ParentMatrix[ 8] * ChildScale[2];
					ChildMatrix[ 9] = ParentMatrix[ 9] * ChildScale[2];
					ChildMatrix[10] = ParentMatrix[10] * ChildScale[2];
					ChildMatrix[11] = ParentMatrix[11];

					ChildMatrix[12] = model->GetPosition().x*ParentMatrix[0] * InvParentScale[0] +
									  model->GetPosition().y*ParentMatrix[4] * InvParentScale[1] +
									  model->GetPosition().z*ParentMatrix[8] * InvParentScale[2] +
									  ParentMatrix[12];

					ChildMatrix[13] = model->GetPosition().x*ParentMatrix[1] * InvParentScale[0] +
									  model->GetPosition().y*ParentMatrix[5] * InvParentScale[1] +
									  model->GetPosition().z*ParentMatrix[9] * InvParentScale[2] +
									  ParentMatrix[13];

					ChildMatrix[14] = model->GetPosition().x*ParentMatrix[ 2] * InvParentScale[0] +
								  	  model->GetPosition().y*ParentMatrix[ 6] * InvParentScale[1] +
									  model->GetPosition().z*ParentMatrix[10] * InvParentScale[2] +
									  ParentMatrix[14];

					// save transformed position

					MissileTransformedPosition[i].x = ChildMatrix[12];
					MissileTransformedPosition[i].y = ChildMatrix[13];
					MissileTransformedPosition[i].z = ChildMatrix[14];

					// save direction vector

					MissileDirection[i].x = -model->GetRightVector().x;
					MissileDirection[i].y = -model->GetRightVector().y;
					MissileDirection[i].z = -model->GetRightVector().z;

					// reset missile time

					MissilesTime[i] = 0;

				}

				//
				
				for (size_t i = 0; i < MissilesFiredCount; ++i)
				{

					if ( !MissileDead[i] )
					{
						MissileFlame[i]->Visible = 1;

						ChildMatrix = glm::value_ptr(Missiles[i]->GetRootModel()->M);

						ChildMatrix[12] = MissileTransformedPosition[i].x + MissilesTime[i] * MissileDirection[i].x * MissileSpeed;
						ChildMatrix[13] = MissileTransformedPosition[i].y + MissilesTime[i] * MissileDirection[i].y * MissileSpeed;
						ChildMatrix[14] = MissileTransformedPosition[i].z + MissilesTime[i] * MissileDirection[i].z * MissileSpeed;

				//		vml::DebugRender.DrawAABBox(view, Missiles[i]->GetRootModel(), vml::colors::Green);

						vml::DebugRender.DrawArrow(view, MissileTransformedPosition[i], MissileTransformedPosition[i] + MissileDirection[i], vml::colors::Green);

						MissilesTime[i] += 0.00001f;

						float mt = (std::clock() - MissileClockStart[i]) / (double)CLOCKS_PER_SEC;

						if (mt > 5)
						{
							MissileDead[i] = 1;
					//		SmokeTrails[i]->FlameOn();

						}

			//			vml::os::Trace("%f\n", mt);
					}
				
				}

			}

			// ------------------------------------------------------------------------------------

			void CreateShardObject()
			{
				int rendermode = vml::models::Model3d::RENDER_SOLID;
				int lighttype = vml::shaders::GlShaderProgram::PBR_POINT_LIGHT;

				//float offy = 10;

				// first group

				// first missile
				/*
				Shards[0] = new vml::objects::Object3d(Object->GetScreenName() + "copter_shard_0");

				Shards[0]->AddModel("base", "fa2040\\cleocopter\\shard.3df",
					glm::vec3(0, 0, 0),
					glm::vec3(0, 0, 0),
					glm::vec3(1, 1, 1),
					rendermode,
					lighttype);

				Shards[0]->Finalize(glm::vec3(-11 + 0.3 + 0.4, 0, -11 + 0.2 + 0.3), glm::vec3(0, 0, 0), glm::vec3(1, 1, 1));

				Shards[0]->GetRootModel()->SetCustomRotation();

				vml::ObjectManager->Add(Shards[0]);

				// second missile

				Shards[1] = new vml::objects::Object3d(Object->GetScreenName() + "copter_shard_1");

				Shards[1]->AddModel("base", "fa2040\\cleocopter\\shard1.3df",
					glm::vec3(0, 0, 0),
					glm::vec3(0, 0, 0),
					glm::vec3(1, 1, 1),
					rendermode,
					lighttype);

				Shards[1]->Finalize(glm::vec3(-11 + 1.6, 0, 11 - 0.5), glm::vec3(0, 0, 0), glm::vec3(1, 1, 1));

				Shards[1]->GetRootModel()->SetCustomRotation();

				vml::ObjectManager->Add(Shards[1]);

				// third missile

				Shards[2] = new vml::objects::Object3d(Object->GetScreenName() + "copter_shard_2");

				Shards[2]->AddModel("base", "fa2040\\cleocopter\\shard2.3df",
					glm::vec3(0, 0, 0),
					glm::vec3(0, 0, 0),
					glm::vec3(1, 1, 1),
					rendermode,
					lighttype);

				Shards[2]->Finalize(glm::vec3(-11 + 20.8, 0, 11 - 0.5), glm::vec3(0, 0, 0), glm::vec3(1, 1, 1));

				Shards[2]->GetRootModel()->SetCustomRotation();

				vml::ObjectManager->Add(Shards[2]);

				// forth missile

				Shards[3] = new vml::objects::Object3d(Object->GetScreenName() + "copter_shard_3");

				Shards[3]->AddModel("base", "fa2040\\cleocopter\\shard3.3df",
					glm::vec3(0, 0, 0),
					glm::vec3(0, 0, 0),
					glm::vec3(1, 1, 1),
					rendermode,
					lighttype);

				Shards[3]->Finalize(glm::vec3(-11 + 20.8, 0, -10 + 2), glm::vec3(0, 0, 0), glm::vec3(1, 1, 1));

				Shards[3]->GetRootModel()->SetCustomRotation();

				vml::ObjectManager->Add(Shards[3]);

				// save original positions

				for (size_t i = 0; i < 4; ++i)
					ShardInitialPosition[i] = Shards[i]->GetPosition();

				//	for (size_t i = 0; i < 4; ++i)
				//		Shards[i]->GetRootModel()->SetInvisibleToTrue();

			//		vml::os::Trace("%f %f %f\n", Shards[0]->GetRootModel()->GetAngles().x , Shards[0]->GetRootModel()->GetAngles().y, Shards[0]->GetRootModel()->GetAngles().z);
				ShardsFiredCount = 0;
				*/
			}

			void EmitShard(const glm::vec3& n)
			{
				/*
				if (ShardsFiredCount < 4)
				{

					glm::vec3 p0 = Shards[0]->GetRootModel()->GetTransformedPosition();
					glm::vec3 up(0, 1, 0);
					glm::vec3 v = glm::cross(up, n);
					glm::vec3 u = glm::cross(n, v);

					//int num = (rand() % 10);
					//float du = (float)num*0.1f;
					//float dv = 1 - du;
					//ShardDirection[ShardsFiredCount]= u * du + n * dv;
					float du = 0.5f;
					float dv = 0.5f;
					ShardDirection[ShardsFiredCount] = u * du + n * dv;

					ShardsFiredCount++;

					//			MissileModel[MissilesFiredCount]->SetInvisibleToTrue();
					//			Missiles[MissilesFiredCount]->GetRootModel()->SetInvisibleToFalse();
					//			MissilesFiredCount++;
				}
				else
				{
					// all shards have been fired
				}
				*/
			}

			void ResetShards()
			{
				/*
				ShardsFiredCount = 0;
				for (size_t i = 0; i < 4; ++i) ShardTime[i] = 0;
				*/
		//		for (size_t i = 0; i < 16; ++i) Shardss[i]->GetRootModel()->SetInvisibleToTrue();
		//		for (size_t i = 0; i < 16; ++i) ShardsModel[i]->SetInvisibleToFalse();
			}
	
			////////

			bool Deploying;
			fa2040::ScientistStack ScientistStack;

			// -------------------------------------------------------------------

			static const unsigned int BUMP_IDLE  = 0;
			static const unsigned int BUMP_RIGHT = 1;
			static const unsigned int BUMP_LEFT  = 2;
			static const unsigned int BUMP_UP    = 3;
			static const unsigned int BUMP_DOWN  = 4;

			// -------------------------------------------------------------------

			float						 Elongazion;
			vml::geo3d::collisions::MTV	 Mtv;
			bool						 Locked;

			// -------------------------------------------------------------------
			// Getter

			int GetDirectionState()												const { return DirectionState; }
			int GetState()														const { return State; }
			int IsFiring()														const { return FirePressed; }
			int IsKeyDown()														const { return KeyDown; }
			vml::models::Model3d   *GetRootModel()								const { return RootModel; }
			vml::models::Model3d   *GetGunModel()								const { return GunModel; }
			vml::models::Model3d   *GetLandingGearModel()						const { return LandingGearModel; }
			vml::models::Model3d   *GetRotorModel()								const { return RotorModel; }
			vml::models::Model3d   *GetRadarModel()								const { return RadarModel; }
			vml::models::Model3d   *GetOpticsModel()							const { return OpticsModel; }
			vml::models::Model3d   *GetWindShieldModel0()						const { return WindShieldModel0; }
			vml::models::Model3d   *GetWindShieldModel1()						const { return WindShieldModel1; }
			vml::models::Model3d   *GetLeftJetModel()							const { return LeftJetModel; }
			vml::models::Model3d   *GetRightJetModel()							const { return RightJetModel; }
			vml::models::Model3d   *GetGunSupportModel()						const { return GunSupportModel; }
			vml::models::Model3d   *GetMissileSupportModel()					const { return MissileSupportModel; }
			vml::models::Model3d   *GetBladeModel()								const { return BladeModel; }
			vml::models::Model3d   *GetMissileModel(int id)						const { return MissileModel[id]; }
			vml::models::Model3d   *GetCircleModel()							const { return CircleModel; }
			vml::objects::Object3d *Get3DObject()								const { return Object; }
			vml::geo3d::collisions::EllipsoidCollider* GetRotorCollider()		const { return RotorCollider; }
			vml::geo3d::collisions::EllipsoidCollider* GetLandingGearCollider() const { return LandingGearCollider; }
			vml::geo3d::collisions::EllipsoidCollider* GetFrontCollider()		const { return FrontCollider; }
			const glm::vec3 &GetDirectionVector()								const { return DirectionVector; }
			int GetBumpFlag()													const { return BumpFlag; }
			bool IsUpKeyPressed()												const { return UpKeyPressed; }
			bool IsDownKeyPressed()												const { return DownKeyPressed; }
			bool IsRightKeyPressed()											const { return RightKeyPressed; }
			bool IsLeftKeyPressed()												const { return LeftKeyPressed; }
			bool SlowMotionBlades()												const { return Blades->Visible==1; }
			bool IsMissileVisible(int id)									    const { return MissileModel[id]->IsInvisible()==1; }
			bool HasLanded()													const { return Landed; }
			bool IsLAndingGearUp()												const { return LandingGearState == 0; }

			// -------------------------------------------------------------------
			
			void ProcessBulletAnimOn()
			{
				//  fire control

				float speed = 4.5;
				float xlimit = -150.0f;

				GunMuzzleFlash->Rotation += glm::vec3(125, 0, 0);
				GunMuzzleFlash->Visible = true;

				Bullet1->Visible = 1;
				Bullet1->Position -= glm::vec3(speed, 0, 0);
				if (Bullet1->Position.x < xlimit) Bullet1->Position = glm::vec3(-9, 0.3f, 0);

				Bullet2->Visible = 1;
				Bullet2->Position -= glm::vec3(speed, 0, 0);
				if (Bullet2->Position.x < xlimit) Bullet2->Position = glm::vec3(-9, 0.3f, 0);

				Bullet3->Visible = 1;
				Bullet3->Position -= glm::vec3(speed, 0, 0);
				if (Bullet3->Position.x < xlimit) Bullet3->Position = glm::vec3(-9, 0.3f, 0);

				Bullet4->Visible = 1;
				Bullet4->Position -= glm::vec3(speed, 0, 0);
				if (Bullet4->Position.x < xlimit) Bullet4->Position = glm::vec3(-9, 0.3f, 0);

				Bullet5->Visible = 1;
				Bullet5->Position -= glm::vec3(speed, 0, 0);
				if (Bullet5->Position.x < xlimit) Bullet5->Position = glm::vec3(-9, 0.3f, 0);

				Bullet6->Visible = 1;
				Bullet6->Position -= glm::vec3(speed, 0, 0);
				if (Bullet6->Position.x < xlimit) Bullet6->Position = glm::vec3(-9, 0.3f, 0);

				Bullet7->Visible = 1;
				Bullet7->Position -= glm::vec3(speed, 0, 0);
				if (Bullet7->Position.x < xlimit) Bullet7->Position = glm::vec3(-9, 0.3f, 0);

			}

			// -------------------------------------------------------------------

			void ProcessBulletAnimCut(vml::views::View *view,const glm::vec3 &hitpoint)
			{
				glm::vec3 bulletpos;
				float dp;

			//	glm::vec3 gunpos = GunModel->GetTransformedPosition();
				glm::vec3 gundir = GunModel->GetRightVector();

//				vml::DebugRender.DrawPoint(hitpoint, vml::colors::Red, view);
//				vml::DebugRender.DrawLine(hitpoint, gunpos, vml::colors::Red, vml::colors::Red, view);

				bulletpos = Bullet1->GetTransformedPosition() - hitpoint;
				dp = (gundir.x*bulletpos.x + gundir.y*bulletpos.y + gundir.z*bulletpos.z);
				if (dp < 0) Bullet1->Visible = 0;

				bulletpos = Bullet2->GetTransformedPosition() - hitpoint;
				dp = (gundir.x*bulletpos.x + gundir.y*bulletpos.y + gundir.z*bulletpos.z);
				if (dp < 0) Bullet2->Visible = 0;

				bulletpos = Bullet3->GetTransformedPosition() - hitpoint;
				dp = (gundir.x*bulletpos.x + gundir.y*bulletpos.y + gundir.z*bulletpos.z);
				if (dp < 0) Bullet3->Visible = 0;

				bulletpos = Bullet4->GetTransformedPosition() - hitpoint;
				dp = (gundir.x*bulletpos.x + gundir.y*bulletpos.y + gundir.z*bulletpos.z);
				if (dp < 0) Bullet4->Visible = 0;

				bulletpos = Bullet5->GetTransformedPosition() - hitpoint;
				dp = (gundir.x*bulletpos.x + gundir.y*bulletpos.y + gundir.z*bulletpos.z);
				if (dp < 0) Bullet5->Visible = 0;

				bulletpos = Bullet6->GetTransformedPosition() - hitpoint;
				dp = (gundir.x*bulletpos.x + gundir.y*bulletpos.y + gundir.z*bulletpos.z);
				if (dp < 0) Bullet6->Visible = 0;

				bulletpos = Bullet7->GetTransformedPosition() - hitpoint;
				dp = (gundir.x*bulletpos.x + gundir.y*bulletpos.y + gundir.z*bulletpos.z);
				if (dp < 0) Bullet7->Visible = 0;

			}

			void ProcessBulletAnimOff()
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
		
			// -------------------------------------------------------------------

			void FuckingEmitSparks(vml::views::View *view)
			{
				
				if (Mtv.HasContactPoints)
				{
					if (Mtv.Collider == RotorCollider)
					{
						vml::TexturedSparkEmitter->AddSphereEmitter(SparkPoints, SparkSize, SparkSpeed*50, SparkSpeedDeviation, Mtv.ContactPoint, SparkLifeSpan*0.05, Mtv.Normal, Elongazion*2);
						StopBlades();
					}
					else
					{
						if (Object->Force.Magnitude > MinimumDamageSpeed)
						{
					//		vml::TexturedSparkEmitter->AddSphereEmitter(SparkPoints, SparkSize, SparkSpeed*10, SparkSpeedDeviation, Mtv.ContactPoint, SparkLifeSpan*0.05, Mtv.Normal, Elongazion);
						}
					}
				}
				
			}

			// -------------------------------------------------------------------
			// Controller

			void Controller(GLFWwindow* window, vml::views::View *view,float deltatime)
			{

				// damping value

				float f, da,db;
				/*
				Damping    = 3.5f;
				f		   = deltatime * Damping;
				Theta	   = RootModel->Rotation.x;
				Phi		   = RootModel->Rotation.y;
				Alpha	   = RootModel->Rotation.z;
				K		   = 5 * f;									// inclination during roll
				TurnSpeed  = 180 * vml::math::DEGTORAD * f;
				ClimbSpeed = 0.4f * f;
				AlphaLimit = K * vml::math::PIDIV4;
				da		   = K * RootModel->Rotation.x;
				db		   = f * 1.2f;								// climb up / down animation speed
				Hit		   = false;
				*/
				
				Damping		= 2.5;
				f			= deltatime * Damping;
				Theta		= RootModel->Rotation.x;
				Phi			= RootModel->Rotation.y;
				Alpha		= RootModel->Rotation.z;
				K			= 5 * f;								// inclination during roll
				TurnSpeed	= 180 * vml::math::DEGTORAD * f;
				ClimbSpeed	= 2.5 * f;
				AlphaLimit	= K * vml::math::PIDIV4;
				da			= K * RootModel->Rotation.x;			// maximum inclination when turining
				db			= f * 1.2f;								// climb up / down animation speed
				Hit			= false;

				// if copter has landed , but rotor is still on 
				// this happen when copter is on rescue pad

				if (Landed)
				{
					// blade animation

					AnimBlade();

					RootModel->Rotation.y = 0;

					if (glfwGetKey(window, GLFW_KEY_UP))
					{
						Object->Force.Magnitude = CruiseForceMagnitude;
						UpKeyPressed			= 1;
						DirectionState			= 4;
						DirectionVector.x		= 0;
						DirectionVector.y		= 1;
						Landed					= false;
					}

					return;
				}

				// this happens when copter land on repair/deploy pad
				// and undergoes repair procedures

				if (ShuttingDown)
				{
						
					SlowDownBlades();

					if (glfwGetKey(window, GLFW_KEY_UP))
					{
						Object->Force.Magnitude = CruiseForceMagnitude;
						UpKeyPressed = 1;
						DirectionState = 4;
						DirectionVector.x = 0;
						DirectionVector.y = 1;
						ShuttingDown =false;
						AnimBlade();
					}

					// store previous values
					
					if (RootModel->Rotation.y > 0)	RootModel->Rotation.y -= 0.001f;
					if (RootModel->Rotation.y < 0)	RootModel->Rotation.y += 0.001f;
					
					RootModel->Rotation.x = 0;

				//	RootModel->Rotation.z += 0.01f;

					Object->Force.Magnitude -= 0.01f;
				
					if (Object->Force.Magnitude < 0) Object->Force.Magnitude = 0;

					if (BladeAngularSpeed > -vml::math::EPSILON && BladeAngularSpeed < vml::math::EPSILON)
					{
						//	vml::os::Trace("%f\n", BladeAngularSpeed);
						ShuttingDown = false;
						RecoverFromShutOff = true;
					}
									
					return;
				}

				if (RecoverFromShutOff)
				{
					if (glfwGetKey(window, GLFW_KEY_UP) && !Deploying )
					{
						BladeAngularSpeed += BladeAcc*1.5f;
						BladeModel->SetInvisibleToFalse();
						RotorModel->Rotate(glm::vec3(0, BladeAngularSpeed, 0));
						TailBladeModel->Rotate(glm::vec3(0, 0, BladeAngularSpeed*1.5f));
					
						if (BladeAngularSpeed > 0.5f)
						{
							BladeModel->SetInvisibleToTrue();
							Blades->Visible = 1;
							RotorModel->Rotate(glm::vec3(0, BladeAngularSpeed, 0));
							TailBladeModel->Rotate(glm::vec3(0, 0, BladeAngularSpeed*1.5f));
							Object->Force.Magnitude = CruiseForceMagnitude;
							UpKeyPressed = 1;
							DirectionState = 4;
							DirectionVector.x = 0;
							DirectionVector.y = 1;
							RecoverFromShutOff = false;
							AnimBlade();
						}
					}
					else
					{
						SlowDownBlades();
					}
									
					return;
				}

				// read key state

				UpKeyPressed        = glfwGetKey(window, GLFW_KEY_UP);
				DownKeyPressed      = glfwGetKey(window, GLFW_KEY_DOWN);
				LeftKeyPressed      = glfwGetKey(window, GLFW_KEY_LEFT);
				RightKeyPressed     = glfwGetKey(window, GLFW_KEY_RIGHT);
				LandingGearPressed  = glfwGetKeyOnce(window, GLFW_KEY_L);
				FirePressed         = glfwGetKey(window, GLFW_KEY_Q);
				LeftShiftPressed	= glfwGetKey(window, GLFW_KEY_LEFT_SHIFT);
				RightShiftPressed   = glfwGetKey(window, GLFW_KEY_RIGHT_SHIFT);
				TabPressed			= glfwGetKey(window, GLFW_KEY_TAB);
				LeftCtrlPressed		= glfwGetKey(window, GLFW_KEY_LEFT_CONTROL);
				RightCtrlPressed    = glfwGetKey(window, GLFW_KEY_RIGHT_CONTROL);
				
				/*
				if (glfwGetKeyOnce(window, GLFW_KEY_S))
				{
//					vml::BumpSparkEmitter->AddSphereEmitter(SparkPoints, SparkSize, SparkSpeed/2, SparkSpeedDeviation/4,RootModel->GetPosition(),SparkPointSize,SparkLifeSpan,glm::vec3(0,0,0));
					
					vml::BillboardedTexturedSparkEmitter->QuadSize = 0.6f;
					vml::BillboardedTexturedSparkEmitter->AddSphereEmitter(SparkPoints, 
						                                                   SparkSize, 
						                                                   SparkSpeed , 
						                                                   SparkSpeedDeviation*0.4f , 
						                                                   RootModel->GetPosition(), 
						                                                   SparkLifeSpan * 0.5f, 
																		   RootModel->GetRightVector(),
																		   glm::vec3(0,-9.8f,0));
				}
				*/
			
				// if helycopter is hit , disable boost

				// turn left or right even if both keys are pressed

				if ( RightKeyPressed && !LeftKeyPressed) LastHorzDirectionState = 0;
				if (!RightKeyPressed &&  LeftKeyPressed) LastHorzDirectionState = 1;
				
				if (RightKeyPressed && LeftKeyPressed )
				{
					if (LastHorzDirectionState == 0)
					{
						RightKeyPressed = 0;
						LeftKeyPressed = 1;
					}

					if (LastHorzDirectionState == 1)
					{
						RightKeyPressed = 1;
						LeftKeyPressed = 0;
					}
				}

				//

				if (UpKeyPressed && !DownKeyPressed) LastVertDirectionState = 0;
				if (!UpKeyPressed && DownKeyPressed) LastVertDirectionState = 1;

				if (UpKeyPressed && DownKeyPressed)
				{
					if (LastVertDirectionState == 0)
					{
						UpKeyPressed = 0;
						DownKeyPressed = 1;
					}

					if (LastVertDirectionState == 1)
					{
						UpKeyPressed = 1;
						DownKeyPressed = 0;
					}
				}

				//

				if (UpKeyPressed && RightKeyPressed)
				{
					if (LeftKeyPressed) LeftKeyPressed = 0;
					if (DownKeyPressed) DownKeyPressed = 0;
				}

				if (UpKeyPressed && LeftKeyPressed)
				{
					if (RightKeyPressed) RightKeyPressed = 0;
					if (DownKeyPressed)  DownKeyPressed  = 0;
				}

				if (DownKeyPressed && RightKeyPressed)
				{
					if (LeftKeyPressed) LeftKeyPressed = 0;
					if (UpKeyPressed)   UpKeyPressed   = 0;
				}

				if (DownKeyPressed && LeftKeyPressed)
				{
					if (RightKeyPressed) RightKeyPressed = 0;
					if (UpKeyPressed)    UpKeyPressed    = 0;
				}

				// set initial direction state

				DirectionState = 0;

				// computer direction vector in a 2d plane
				
				if (RightKeyPressed) DirectionState |= 1;
				if (LeftKeyPressed)  DirectionState |= 2;
				if (UpKeyPressed)    DirectionState |= 4;
				if (DownKeyPressed)  DirectionState |= 8;
				
				DirectionVector = glm::vec3(0, 0, 0);

				KeyDown = false;
				
				if (!(LeftCtrlPressed || RightCtrlPressed))
				{

					if (!(LeftShiftPressed || RightShiftPressed))
					{
						if (DirectionState ==  1) { DirectionVector.x =  1; DirectionVector.y =  0; KeyDown = true; }
						if (DirectionState ==  2) { DirectionVector.x = -1; DirectionVector.y =  0; KeyDown = true; }
						if (DirectionState ==  4) { DirectionVector.x =  0; DirectionVector.y =  1; KeyDown = true; }
						if (DirectionState ==  5) { DirectionVector.x =  1; DirectionVector.y =  1; KeyDown = true; }
						if (DirectionState ==  6) { DirectionVector.x = -1; DirectionVector.y =  1; KeyDown = true; }
						if (DirectionState ==  8) { DirectionVector.x =  0; DirectionVector.y = -1; KeyDown = true; }
						if (DirectionState ==  9) { DirectionVector.x =  1; DirectionVector.y = -1; KeyDown = true; }
						if (DirectionState == 10) { DirectionVector.x = -1; DirectionVector.y = -1; KeyDown = true; }
					}
					
					if (LeftShiftPressed || RightShiftPressed)
					{
						if (DirectionState ==  4) { DirectionVector.x = 0; DirectionVector.y =  1; KeyDown = true; }
						if (DirectionState ==  5) { DirectionVector.x = 0; DirectionVector.y =  1; KeyDown = true; }
						if (DirectionState ==  6) { DirectionVector.x = 0; DirectionVector.y =  1; KeyDown = true; }
						if (DirectionState ==  8) { DirectionVector.x = 0; DirectionVector.y = -1; KeyDown = true; }
						if (DirectionState ==  9) { DirectionVector.x = 0; DirectionVector.y = -1; KeyDown = true; }
						if (DirectionState == 10) { DirectionVector.x = 0; DirectionVector.y = -1; KeyDown = true; }
					}
					
				}
							
				float bumpspeedx = 0.4f;

				// bump right
				
				if (BumpFlag == BUMP_RIGHT)
				{
				//	LeftKeyPressed = 1;
				//	DirectionState    = 0;
				//	DirectionVector.x = 0;
				//	DirectionVector.y = 0;
				//	KeyDown = false;

					glm::vec3  &Velocity = Object->GetVelocity();
					float speed = glm::length(Velocity)*bumpspeedx;
					Velocity += glm::vec3(speed, 0, 0);
					
					RootModel->Rotation.x += 0.5f;
					RootModel->Rotation.y += 0.005f*(RootModel->Rotation.y - vml::math::PI);

		//			vml::os::Trace("%d %f %f\n", BumpFlag, RootModel->Rotation.x, RootModel->Rotation.y);

					if (fabs(RootModel->Rotation.y) > 0)
					{
						BumpFlag = BUMP_IDLE;
					}

				//	if (RootModel->Rotation.x > vml::math::PIDIV4)
				//		RootModel->Rotation.x = vml::math::PIDIV4;

					FuckingEmitSparks(view);
						
				}

				// bump left

				if (BumpFlag == BUMP_LEFT)
				{
				//	RightKeyPressed = 1;
				//	DirectionState    = 0;
				//	DirectionVector.x = 0;
				//	DirectionVector.y = 0;
				//	KeyDown = false;
			
					glm::vec3  &Velocity = Object->GetVelocity();
					float speed = glm::length(Velocity)*bumpspeedx;
					Velocity -= glm::vec3(speed, 0, 0);

					RootModel->Rotation.x -= 0.5f;
					RootModel->Rotation.y -= 0.005f*(RootModel->Rotation.y - vml::math::PI);

					if (fabs(RootModel->Rotation.y) > 0)
					{
						BumpFlag = BUMP_IDLE;
					}

//					vml::os::Trace("%d %f %f\n", BumpFlag, RootModel->Rotation.x, RootModel->Rotation.y);

				//	if (RootModel->Rotation.x < vml::math::PIDIV4)
				//		RootModel->Rotation.x = vml::math::PIDIV4;

			//		vml::os::Trace("rotor collider %f %f %f\n", Mtv.ContactPoint.x,Mtv.ContactPoint.y,Mtv.ContactPoint.z);

					FuckingEmitSparks(view);
					
				}

				// bump up

				if (BumpFlag == BUMP_UP)
				{
					glm::vec3  &Velocity = Object->GetVelocity();
					float speed = glm::length(Velocity)*0.25f;
					Velocity += glm::vec3(0, speed, 0);

					// add pitch

					RootModel->Rotation.y += 0.05f*(RootModel->Rotation.y - vml::math::PI);

					// limit pitchangle

					if (RootModel->Rotation.y <= -PitchLimit * 0.125f)
					{
						RootModel->Rotation.y = -PitchLimit * 0.125f;
						BumpFlag = BUMP_IDLE;
					}

					/*
					glm::vec3  &Velocity = Object->GetVelocity();
					float speed = glm::length(Velocity);
					float eps = vml::math::EPSILON;
					if (speed > -eps && speed < eps) speed = eps;

					UpKeyPressed = 1;
					DirectionState = 4;
					DirectionVector.x = 0;
					DirectionVector.y = 0;
					KeyDown = true;

					// add some right to left bump

					if (Object->GetRightVector().x < 0)
					{
						RootModel->Rotation.x += 0.04f;
						if (RootModel->Rotation.x > vml::math::PIDIV4)
							RootModel->Rotation.x = vml::math::PIDIV4;
					}
					else
					{
						RootModel->Rotation.x -= 0.04f;
						if (RootModel->Rotation.x < -vml::math::PIDIV4)
							RootModel->Rotation.x = -vml::math::PIDIV4;
					}

					// ad pitch

					RootModel->Rotation.y -= 0.025f  / speed;
					
					// limit pitchangle

					if (RootModel->Rotation.y <= -PitchLimit*0.125f)
					{
						RootModel->Rotation.y = -PitchLimit*0.125f;
						BumpFlag = BUMP_IDLE;
					}
					*/
					FuckingEmitSparks(view);
				}

				// bump down

				if (BumpFlag == BUMP_DOWN)
				{
				//	DownKeyPressed    = 0;
				//	DirectionState    = 0;
				//	DirectionVector.x = 0;
				//	DirectionVector.y = 0;
				//	KeyDown = true;

					// add some right to left bump

				//	if (Object->GetRightVector().x < 0)
				//	{
				//		RootModel->Rotation.x += 0.04f;
				//		if (RootModel->Rotation.x > vml::math::PIDIV4)
				//			RootModel->Rotation.x = vml::math::PIDIV4;
				//	}
				//	else
				//	{
				//		RootModel->Rotation.x -= 0.04f;
				//		if (RootModel->Rotation.x < -vml::math::PIDIV4)
				//			RootModel->Rotation.x = -vml::math::PIDIV4;
				//	}

					glm::vec3  &Velocity = Object->GetVelocity();
					float speed = glm::length(Velocity)*0.25f;
					Velocity -= glm::vec3(0, speed, 0);

					// add pitch

					RootModel->Rotation.y -= 0.05f*(RootModel->Rotation.y - vml::math::PI);

					// limit pitchangle

					if (RootModel->Rotation.y >= PitchLimit)
					{
						RootModel->Rotation.y = PitchLimit;
						BumpFlag = BUMP_IDLE;
					}

			//		vml::os::Trace("%d %f %f\n", BumpFlag, RootModel->Rotation.x, RootModel->Rotation.y);

					/*
					DownKeyPressed = 1;
					DirectionState = 8;
					DirectionVector.x = 0;
					DirectionVector.y = 0;
					KeyDown = true;

					// add some right to left bump

					if (Object->GetRightVector().x < 0)
					{
						RootModel->Rotation.x += 0.04f;
						if (RootModel->Rotation.x > vml::math::PIDIV4)
							RootModel->Rotation.x = vml::math::PIDIV4;
					}
					else
					{
						RootModel->Rotation.x -= 0.04f;
						if (RootModel->Rotation.x < -vml::math::PIDIV4)
							RootModel->Rotation.x = -vml::math::PIDIV4;
					}
				
					// add pitch

					RootModel->Rotation.y += 0.025f;

					// limit pitchangle

					if (RootModel->Rotation.y >= PitchLimit)
					{
						RootModel->Rotation.y = PitchLimit;
						BumpFlag = BUMP_IDLE;
					}
					*/			
					FuckingEmitSparks(view);
				
				}

			//	vml::os::Trace("%d %f\n", BumpFlag, RootModel->Rotation.y);

				// boost control

				Object->Force.Magnitude = CruiseForceMagnitude;

				JetFlame1->Visible = 0;
				JetFlame2->Visible = 0;

				if (TabPressed)
				{
					// flame animation
					
					float t = JetFlameCounter / 25;
					float f = 0.25f + t * (1 - 0.25);

					if ( f > 1) 	
					{
						JetFlameCounter = 25; 
						f = 1;	
					}
					
					float fx = 4.8 + t * (8.5 -4.8);
					JetFlameCounter += 1;
									
					JetFlame1->Scaling  = glm::vec3(10, 3, 2)*f;
					JetFlame2->Scaling  = glm::vec3(10, 3, 2)*f;
					JetFlame1->Position = glm::vec3(fx, 0.1, 0);
					JetFlame2->Position = glm::vec3(fx, 0.1, 0);
					
					// checkk direction

					if ( DirectionState )
					{
						Object->Force.Magnitude = BoostForceMagnitude;
						JetFlame1->Visible = 1;
						JetFlame2->Visible = 1;
						JetFlame1->Rotation.x += 0.5f;
						JetFlame2->Rotation.x += 0.5f;
					}
					else
					{
						// if direction state is 0
						// then check if copter is oriented 
						// towards righ or left and boost in 
						// that direction

						Object->Force.Magnitude = BoostForceMagnitude;
						JetFlame1->Visible = 1;
						JetFlame2->Visible = 1;
						JetFlame1->Rotation.x += 0.5f;
						JetFlame2->Rotation.x += 0.5f;

						if ( RootModel->GetRightVector().x > vml::math::EPSILON)
						{
							LeftKeyPressed = 1;
							DirectionState = 2;
							DirectionVector.x = -1; 
							DirectionVector.y =  0; 
							KeyDown = true; 
						}
						else if (RootModel->GetRightVector().x < vml::math::EPSILON)
						{
							RightKeyPressed = 1;
							DirectionState = 1;
							DirectionVector.x = 1;
							DirectionVector.y = 0;
							KeyDown = true;

						}
					}
				}
				else
				{	
					JetFlame1->Visible = 1;
					JetFlame2->Visible = 1;

					float t = JetFlameCounter / 25;
					float f = 0.25f + t * (1 - 0.25);

					if (f < 0.25f)
					{
						JetFlameCounter = 0;
						f = 1;
						JetFlame1->Visible = 0;
						JetFlame2->Visible = 0;
					}

					float fx = 4.8 + t * (-4.8+8.5);

					JetFlameCounter -= 1;

					JetFlame1->Scaling = glm::vec3(10, 3, 2)*f;
					JetFlame2->Scaling = glm::vec3(10, 3, 2)*f;
					JetFlame1->Position = glm::vec3(fx, 0.1, 0);
					JetFlame2->Position = glm::vec3(fx, 0.1, 0);
					
				}

				// add Yaw 
				
				if (RightKeyPressed && State != 1)
				{
					RootModel->Rotation.x += TurnSpeed;
				}

				if (LeftKeyPressed && State != 2)
				{
					RootModel->Rotation.x -= TurnSpeed;
				}

				// Roll control

				if (RootModel->Rotation.z >= 0 && RootModel->Rotation.x <= 0)
				{
					RootModel->Rotation.z = 0;
					RootModel->Rotation.x -= da;
					State = 2;
				}
				
				// inclination when going left or right

				if (RootModel->Rotation.z <= -vml::math::PI && RootModel->Rotation.x >= 0)
				{
					RootModel->Rotation.z = -vml::math::PI;
					RootModel->Rotation.x -= da;
					State = 1;
				}
				
				float bowspeedup = 0.05f;
				float bowspeeddown = 0.005f;

				if (RightKeyPressed && State == 1 && !DownKeyPressed && !UpKeyPressed )
				{
					if (RootModel->Rotation.y > 0)
					{
						RootModel->Rotation.y -= bowspeedup *(RootModel->Rotation.y - PitchLimit * 0.5f);
					}
					else
					{
						RootModel->Rotation.y -= bowspeeddown *(RootModel->Rotation.y - vml::math::PI - PitchLimit * 0.5f);
					}
				}

				if (LeftKeyPressed && State == 2 && !DownKeyPressed && !UpKeyPressed )
				{
					if (RootModel->Rotation.y > 0)
					{
						RootModel->Rotation.y -= bowspeedup*(RootModel->Rotation.y - PitchLimit * 0.5f);
					}
					else
					{
						RootModel->Rotation.y -= bowspeeddown *(RootModel->Rotation.y - vml::math::PI - PitchLimit * 0.5f);
					}
				}
			
				// Roll control at border conditions

				if (RootModel->Rotation.z == 0.0f && RootModel->Rotation.x >= 0)
					State = 0;

				if (RootModel->Rotation.z == -vml::math::PI && RootModel->Rotation.x <= 0)
					State = 0;

				// transition state from left to right 

				if (State == 0)
				{
					// inclination

					RootModel->Rotation.z -= da;

					// roll impulse 

					if (dAlpha >= -AlphaLimit && dAlpha <= AlphaLimit)
						RootModel->Rotation.x -= da;

				}

				// up and down controls

				// collective control

				if (!UpKeyPressed && DownKeyPressed )
				{
					RootModel->Rotation.y += db;

					// limit pitchangle

					if (RootModel->Rotation.y >= PitchLimit)
					{
						RootModel->Rotation.y = PitchLimit;
						AccY = 0.0f;
					}

				}

				if (!DownKeyPressed && UpKeyPressed)
				{
					RootModel->Rotation.y -= db;

					// limit pitchangle

					if (RootModel->Rotation.y <= -PitchLimit)
					{
						RootModel->Rotation.y = -PitchLimit;
						AccY = 0.0f;
					}

				}

				// recoil to front position from up or don position

				float eps = 0.01f;

				if (!UpKeyPressed && !DownKeyPressed && !RightKeyPressed && !LeftKeyPressed)
				{
					float y = RootModel->Rotation.y;
					
					if (y > 0)
					{
						AccY -= ClimbSpeed * vml::math::DEGTORAD;
						RootModel->Rotation.y += AccY;
					}
					else if (y < 0)
					{
						AccY += ClimbSpeed * vml::math::DEGTORAD;
						RootModel->Rotation.y += AccY;
					}

					{
						AccY = 0;
						RootModel->Rotation.y *= 0.9f;
					}
				//	vml::os::Trace("%f\n", y);
					/*
					if (y > eps)
					{
						AccY -= ClimbSpeed * vml::math::DEGTORAD;
						RootModel->Rotation.y += AccY;
					}
					else if ( y<-eps )
					{
						AccY += ClimbSpeed * vml::math::DEGTORAD;
						RootModel->Rotation.y += AccY;
					}
					if (y > -eps && y < eps)
					{
						AccY = 0;
						RootModel->Rotation.y = 0;
					}
					*/

				//	vml::os::Trace("%f\n", y*vml::math::RADTODEG);

				}
							   		
				// landing gear
				
				if (LandingGearPressed)
				{
					if (LandingGearState == 0)
					{
						LandingGearState = 2;
					}
					else
					{
						if (LandingGearState == 1)
						{
							LandingGearState = 3;
						}
						else
						{
							if (LandingGearState == 2)
							{
								LandingGearState = 3;
							}
							else
							{
								if (LandingGearState == 3)
								{
									LandingGearState = 2;
								}
							}
						}
					}
				}

				// landing gear retracted

//				if (LandingGearState == 1)
//				{
//				}

				if (LandingGearState == 2)
				{
					if (LandingGearModel->GetPosY() < -1.0f)
						LandingGearModel->MoveY(0.05f);
					else LandingGearState = 1;
				}

				if (LandingGearState == 3)
				{
					if (LandingGearModel->GetPosY() > -4.0f)
						LandingGearModel->MoveY(-0.05f);
					else LandingGearState = 0;
				}

//				vml::os::Trace("%d %f\n", LandingGearState, LandingGearModel->GetPosY());

				// bullet anim is process outside this function
				// since we need to capture keystrokes from glfw window

				// blade animation

				AnimBlade();

				// store previous values

				PrevTheta = RootModel->Rotation.x;
				PrevPhi = RootModel->Rotation.y;
				PrevAlpha = RootModel->Rotation.z;

				// compute deltas

				dAlpha = PrevAlpha - Alpha;
				dPhi   = PrevPhi - Phi;
				dTheta = PrevTheta - Theta;

				// missile controller

				MissileController(view);

			}
		
			// -----------------------------------------------------------------------
			// collison between ray and ellipsoid collider
			
			bool EnemyRayEllipsoidCollision(vml::views::View *view,const glm::vec3 &spherepos, const float sphereradius, 
										    const glm::vec3& gunpos, const glm::vec3& gundir,
										    vml::geo3d::collisions::EllipsoidCollider *collider,
										    glm::vec3 &nearesthitpoint)
			{
				if (vml::geo3d::intersections::SphereVsRay(spherepos, sphereradius, gunpos, gundir) == vml::geo3d::intersections::DO_INTERSECTS)
				{
					float t1, t2;
					glm::vec3 u1, u2;

					if (vml::geo3d::intersections::EllipsoidVsRay(collider->GetPosition(),
																  collider->GetRightVector(),
																  collider->GetUpVector(),
																  collider->GetForwardVector(),
																  collider->GetRadii(),
																  gunpos, gundir,
																  t1, t2,
																  u1, u2)==vml::geo3d::intersections::DO_INTERSECTS)
					{

						if (t1 > 0)
						{

							nearesthitpoint = u1;

							//	vml::DebugRender.DrawColliderEllipsoid(collider, view);
							//	vml::DebugRender.DrawPoint(NearestHitPoint, vml::colors::Red, view);

							return 1;
						}

					}
				}

				return 0;
			}
			
			// -------------------------------------------------------------------
			// Object creation

			void CreateObject(const std::string &gameprojectdir)
			{
				Object = new vml::objects::Object3d("cleocopter");

				int rendermode = vml::models::Model3d::RENDER_SOLID;
				int lighttype = vml::shaders::GlShaderProgram::PBR_POINT_LIGHT;
				
		//		rendermode = vml::models::Model3d::RENDER_WIRE;

				RootModel = Object->AddModel("body",
											 "fa2040\\cleocopter\\body3.3df",
											 glm::vec3(0, 0, 0),
											 glm::vec3(0, 0, 0),
											 glm::vec3(1, 1, 1),
											 rendermode ,
											 lighttype);
				
				WindShieldModel0 = Object->AddModel("windshiled1",
												    "fa2040\\cleocopter\\windshield1.3df",
												    glm::vec3(-10.342009f, 0.43f, 0.066f),
												    glm::vec3(0, 0, 0),
												    glm::vec3(1, 1, 1),
												    rendermode,
												    lighttype);

				WindShieldModel1 = Object->AddModel("windshiled2",
												    "fa2040\\cleocopter\\windshield2.3df",
												    glm::vec3(-0.41f, 0.2f, 0.0f),
												    glm::vec3(0, 0, 0),
												    glm::vec3(1, 1, 1),
												    rendermode,
												    lighttype);

				OpticsModel= Object->AddModel("optics1",
											  "fa2040\\cleocopter\\optics1.3df",
											  glm::vec3(-14.633993f, -1.355003f, 0.062999f),
											  glm::vec3(0, 0, 0),
											  glm::vec3(1, 1, 1),
											  rendermode,
											  lighttype);

				   RightJetModel = Object->AddModel("rightjet",
												    "fa2040\\cleocopter\\rightjet.3df",
												    glm::vec3(-2.8, 0.2, -2.34),
												    glm::vec3(0, 0, 0),
												    glm::vec3(1.2, 1.2, 1.2),
												    rendermode,
												    lighttype);

				 LeftJetModel =	Object->AddModel("leftjet",
											 	 "fa2040\\cleocopter\\leftjet.3df",
											  	 glm::vec3(-2.8, 0.2,  2.34),
												 glm::vec3(0, 0, 0),
												 glm::vec3(1.2, 1.2, 1.2),
												 rendermode,
												 lighttype);

				LandingGearModel  = Object->AddModel("landinggear",
													 "fa2040\\cleocopter\\landinggear.3df",
													 glm::vec3(-4.633993f, -3.355003f, 0.063f),
													 glm::vec3(0, 0, 0),
													 glm::vec3(1, 1, 1),
													 rendermode,
													 lighttype);

				GunSupportModel=	Object->AddModel("gunsupport",
													 "fa2040\\cleocopter\\gunsupport.3df",
													 glm::vec3(-9.253962f, -2.955003f, 0.062999f),
													 glm::vec3(0, 0, 0),
													 glm::vec3(1, 1, 1),
													 rendermode,
													 lighttype);

				RotorModel = Object->AddModel("rotor1",
											  "fa2040\\cleocopter\\rotor1.3df",
											  glm::vec3(-6.199996f, 2.3f, 0.075999f),
											  glm::vec3(0, 0, 0),
											  glm::vec3(1, 1, 1),
											  rendermode,
											  lighttype);

				TailBladeModel= Object->AddModel("tailblade",
												 "fa2040\\cleocopter\\tailblade.3df",
												 glm::vec3(11.000000, -1.300000, 0.000001),
												 glm::vec3(0, 0, 0),
												 glm::vec3(1, 1, 1),
												 rendermode,
												 lighttype);

				BladeModel = Object->AddModel("blade1",
											  "fa2040\\cleocopter\\blade1.3df",
											  glm::vec3(0.0f, 0.34f, 0.0f),
											  glm::vec3(0, 0, 0),
											  glm::vec3(1, 1, 1),
											  rendermode,
											  lighttype);

				 MissileSupportModel= Object->AddModel("missilesupport",
													   "fa2040\\cleocopter\\missilesupport2.3df",
													   glm::vec3(-1.0f, -2.42f, 0.0f),
													   glm::vec3(0, 0, 0),
													   glm::vec3(1, 1, 1),
													   rendermode,
													   lighttype);

				RadarModel = Object->AddModel("radar1",
											 "fa2040\\cleocopter\\radar1.3df",
											 glm::vec3(-6.199996f, 3.5f, 0.075999f),
											 glm::vec3(0, 0, 0),
											 glm::vec3(1, 1, 1),
											 rendermode,
											 lighttype);

				  GunModel= Object->AddModel("gun1",
											 "fa2040\\cleocopter\\gun1.3df",
											 glm::vec3(-2.0f, -0.5f, 0.0f),
											 glm::vec3(0, 0, 0),
											 glm::vec3(1, 1, 1),
											 rendermode,
											 lighttype);

				  CircleModel = Object->AddModel("circle",
											  "fa2040\\cleocopter\\circle5.3df",
											  glm::vec3(0.0f, 0.34f, 0.0f),
											  glm::vec3(0, 0, 0),
											  glm::vec3(14, 14, 14),
											  rendermode,
											  lighttype);
				
				// first missile group

				MissileModel[0] = Object->AddModel("missile1_1",
													"fa2040\\cleocopter\\missile1.3df",
													glm::vec3(0.57f, -0.92f, 4.39f),
													glm::vec3(0, 0, 0),
													glm::vec3(1, 1, 1),
													rendermode,
													lighttype);

				MissileModel[1] = Object->AddModel("missile1_2",
												    "fa2040\\cleocopter\\missile1.3df",
												    glm::vec3(0.57f, -0.92f, 3.97f),
												    glm::vec3(0, 0, 0),
												    glm::vec3(1, 1, 1),
												    rendermode,
												    lighttype);

				MissileModel[2] = Object->AddModel("missile1_3",
													"fa2040\\cleocopter\\missile1.3df",
													glm::vec3(0.57f, -0.4f, 4.44f),
													glm::vec3(0, 0, 0),
													glm::vec3(1, 1, 1),
													rendermode,
													lighttype);

				MissileModel[3] = Object->AddModel("missile1_4",
													"fa2040\\cleocopter\\missile1.3df",
													glm::vec3(0.57f, -0.4f, 3.92f),
													glm::vec3(0, 0, 0),
													glm::vec3(1, 1, 1),
													rendermode,
													lighttype);

				// second missile group

				MissileModel[4] = Object->AddModel("missile1_5",
												 "fa2040\\cleocopter\\missile1.3df",
												 glm::vec3(-1.14f, -0.47f, 2.77f),
												 glm::vec3(0, 0, 0),
												 glm::vec3(1, 1, 1),
												 rendermode,
												 lighttype);

				MissileModel[5] = Object->AddModel("missile1_6",
												 "fa2040\\cleocopter\\missile1.3df",
												 glm::vec3(-1.14f, -0.47f, 2.35f),
												 glm::vec3(0, 0, 0),
												 glm::vec3(1, 1, 1),
												 rendermode,
												 lighttype);

				MissileModel[6] = Object->AddModel("missile1_7",
												 "fa2040\\cleocopter\\missile1.3df",
												 glm::vec3(-1.14f,  0.05f, 2.82f),
												 glm::vec3(0, 0, 0),
												 glm::vec3(1, 1, 1),
												 rendermode,
												 lighttype);

				MissileModel[7] = Object->AddModel("missile1_8",
													"fa2040\\cleocopter\\missile1.3df",
													glm::vec3(-1.14f,  0.05f, 2.3f),
													glm::vec3(0, 0, 0),
													glm::vec3(1, 1, 1),
													rendermode,
													lighttype);

				// third missile group

				MissileModel[8] = Object->AddModel("missile1_9",
													"fa2040\\cleocopter\\missile1.3df",
													glm::vec3(-1.14f, -0.47f, -2.37f),
													glm::vec3(0, 0, 0),
													glm::vec3(1, 1, 1),
													rendermode,
													lighttype);

				MissileModel[9] = Object->AddModel("missile1_10",
													 "fa2040\\cleocopter\\missile1.3df",
													 glm::vec3(-1.14f, -0.47f, -2.79f),
													 glm::vec3(0, 0, 0),
													 glm::vec3(1, 1, 1),
													 rendermode,
													 lighttype);

				MissileModel[10] = Object->AddModel("missile1_11",
													 "fa2040\\cleocopter\\missile1.3df",
													 glm::vec3(-1.14f, 0.05f, -2.32f),
													 glm::vec3(0, 0, 0),
													 glm::vec3(1, 1, 1),
													 rendermode,
													 lighttype);

				MissileModel[11] = Object->AddModel("missile1_12",
													 "fa2040\\cleocopter\\missile1.3df",
													 glm::vec3(-1.14f, 0.05f, -2.84f),
													 glm::vec3(0, 0, 0),
													 glm::vec3(1, 1, 1),
													 rendermode,
													 lighttype);

				// forth missile group

				MissileModel[12] = Object->AddModel("missile1_13",
													 "fa2040\\cleocopter\\missile1.3df",
													 glm::vec3(0.57f, -0.92f, -3.979994f),
													 glm::vec3(0, 0, 0),
													 glm::vec3(1, 1, 1),
													 rendermode,
													 lighttype);

				MissileModel[13] = Object->AddModel("missile1_14",
													 "fa2040\\cleocopter\\missile1.3df",
													 glm::vec3(0.57f, -0.92f, -4.399993f),
													 glm::vec3(0, 0, 0),
													 glm::vec3(1, 1, 1),
													 rendermode,
													 lighttype);

				MissileModel[14] = Object->AddModel("missile1_15",
													 "fa2040\\cleocopter\\missile1.3df",
													 glm::vec3(0.57f, -0.4f, -3.929995f),
													 glm::vec3(0, 0, 0),
													 glm::vec3(1, 1, 1),
													 rendermode,
													 lighttype);

				MissileModel[15] = Object->AddModel("missile1_16",
													 "fa2040\\cleocopter\\missile1.3df",
													 glm::vec3(0.57f, -0.4f, -4.449992f),
													 glm::vec3(0, 0, 0),
													 glm::vec3(1, 1, 1),
													 rendermode,
													 lighttype);
												
				// end of missile groups

				// attach each object to each other

				Object->Link("body", "windshiled1");
				Object->Link("windshiled1", "windshiled2");
				Object->Link("body", "optics1");
				Object->Link("body", "landinggear");
				Object->Link("body", "gunsupport");
				Object->Link("body", "rotor1");
				Object->Link("body", "tailblade");
				Object->Link("rotor1", "blade1");
				Object->Link("rotor1", "circle");
				Object->Link("body", "missilesupport");
				Object->Link("body", "radar1");
				Object->Link("gunsupport","gun1");
				Object->Link("body", "rightjet");
				Object->Link("body", "leftjet");

				// attach misiles
				
				Object->Link("missilesupport", "missile1_1");
				Object->Link("missilesupport", "missile1_2");
				Object->Link("missilesupport", "missile1_3");
				Object->Link("missilesupport", "missile1_4");

				Object->Link("missilesupport", "missile1_5");
				Object->Link("missilesupport", "missile1_6");
				Object->Link("missilesupport", "missile1_7");
				Object->Link("missilesupport", "missile1_8");

				Object->Link("missilesupport", "missile1_9");
				Object->Link("missilesupport", "missile1_10");
				Object->Link("missilesupport", "missile1_11");
				Object->Link("missilesupport", "missile1_12");

				Object->Link("missilesupport", "missile1_13");
				Object->Link("missilesupport", "missile1_14");
				Object->Link("missilesupport", "missile1_15");
				Object->Link("missilesupport", "missile1_16");
				
				// end of missile group

				// finalize object
				
				Object->Finalize(glm::vec3(0, 0, 0), glm::vec3(0, 0, 0), glm::vec3(1.2, 1.2, 1.2));

//				Object->SetAABoundingBoxToTrue();
				Object->SetPosition(0, 0, 0);

				Object->Force.Magnitude   = CruiseForceMagnitude;
				Object->ForceRb.Magnitude = 0.5f;

				vml::ObjectManager->Add(Object);

				// set body model parameters

				RootModel->SetPolarRotation();
				RootModel->SetAngles(-1, 0, 1);					// start with '2' orientation state for the controller
																// becasue cleo-copter is oriented towards the left of player

				//		RootModel->SetSelectedToTrue();
				//		RootModel->SetRefSystemToTrue();

				// set landing gear model parameters

				LandingGearModel->UnlockPosition();
				CircleModel->SetInvisibleToTrue();

				LandingGearState		= 0;
				BumpFlag				= 0;

				// muzzleflash

				GunMuzzleFlash = new vml::overlays::TexturedQuadFan();
				GunMuzzleFlash->Create(2,"cleocopter\\MuzzleFlashOverlay","fa2040\\cleocopter\\muzzleflash2.png");
				GunMuzzleFlash->AttachModel(GunModel);
				GunMuzzleFlash->Scaling  = glm::vec3(8, 3, 3)*2.5f;
				GunMuzzleFlash->Position = glm::vec3(-13.0f, 0.3f, 0.0f),
				GunMuzzleFlash->Rotation = glm::vec3(0, 0, 0);
				GunMuzzleFlash->Visible = 0;

				// add it to overlays manager

				vml::OverlaysManager->Add(GunMuzzleFlash);

				// bullet

				Bullet1 = new vml::overlays::TexturedQuadFan();
				Bullet1->Create(2,"cleocopter\\bullet1", "fa2040\\cleocopter\\bullet1.png");
				Bullet1->AttachModel(GunModel);
				Bullet1->Scaling  = glm::vec3(10, 3, 3)*1.5f;
				Bullet1->Position = glm::vec3(-9.0f, 0.3f, 0.0f);
				Bullet1->Rotation = glm::vec3(0, 0, 0);
				Bullet1->Visible = 0;
				
				// add it to overlays manager

				vml::OverlaysManager->Add(Bullet1);

				// bullet

				Bullet2 = new vml::overlays::TexturedQuadFan();
				Bullet2->Create(2,"cleocopter\bullet2", "fa2040\\cleocopter\\bullet1.png");
				Bullet2->AttachModel(GunModel);
				Bullet2->Scaling = glm::vec3(10, 3, 3)*1.5f;
				Bullet2->Position = glm::vec3(-9.0f - 20, 0.3f, 0.0f);
				Bullet2->Rotation = glm::vec3(0, 0, 0);
				Bullet2->Visible = 0;

				// add it to overlays manager

				vml::OverlaysManager->Add(Bullet2);

				// bullet

				Bullet3 = new vml::overlays::TexturedQuadFan();
				Bullet3->Create(2,"cleocopter\bullet3", "fa2040\\cleocopter\\bullet1.png");
				Bullet3->AttachModel(GunModel);
				Bullet3->Scaling = glm::vec3(10, 3, 3)*1.5f;
				Bullet3->Position = glm::vec3(-9 - 40, 0.3f, 0.0f);
				Bullet3->Rotation = glm::vec3(0, 0, 0);
				Bullet3->Visible = 0;

				// add it to overlays manager

				vml::OverlaysManager->Add(Bullet3);

				// bullet

				Bullet4 = new vml::overlays::TexturedQuadFan();
				Bullet4->Create(2,"cleocopter\bullet4", "fa2040\\cleocopter\\bullet1.png");
				Bullet4->AttachModel(GunModel);
				Bullet4->Scaling = glm::vec3(10, 3, 3)*1.5f;
				Bullet4->Position = glm::vec3(-9 - 60, 0.3f, 0.0f);
				Bullet4->Rotation = glm::vec3(0, 0, 0);
				Bullet4->Visible = 0;

				// add it to overlays manager

				vml::OverlaysManager->Add(Bullet4);

				// bullet

				Bullet5 = new vml::overlays::TexturedQuadFan();
				Bullet5->Create(2,"cleocopter\bullet5", "fa2040\\cleocopter\\bullet1.png");
				Bullet5->AttachModel(GunModel);
				Bullet5->Scaling = glm::vec3(10, 3, 3)*1.5f;
				Bullet5->Position = glm::vec3(-9 - 80, 0.3f, 0.0f);
				Bullet5->Rotation = glm::vec3(0, 0, 0);
				Bullet5->Visible = 0;

				// add it to overlays manager

				vml::OverlaysManager->Add(Bullet5);
				
				// bullet

				Bullet6 = new vml::overlays::TexturedQuadFan();
				Bullet6->Create(2,"cleocopter\bullet6", "fa2040\\cleocopter\\bullet1.png");
				Bullet6->AttachModel(GunModel);
				Bullet6->Scaling = glm::vec3(10, 3, 3)*1.5f;
				Bullet6->Position = glm::vec3(-9 - 100, 0.3f, 0.0f);
				Bullet6->Rotation = glm::vec3(0, 0, 0);
				Bullet6->Visible = 0;

				// add it to overlays manager

				vml::OverlaysManager->Add(Bullet6);

				// bullet
				
				Bullet7 = new vml::overlays::TexturedQuadFan();
				Bullet7->Create(2,"cleocopter\bullet7", "fa2040\\cleocopter\\bullet1.png");
				Bullet7->AttachModel(GunModel);
				Bullet7->Scaling = glm::vec3(10, 3, 3)*1.5f;
				Bullet7->Position = glm::vec3(-9 - 120, 0.3f, 0.0f);
				Bullet7->Rotation = glm::vec3(0, 0, 0);
				Bullet7->Visible = 0;

				// add it to overlays manager

				vml::OverlaysManager->Add(Bullet7);
				
				// jetflame 1 overlay

				JetFlame1 = new vml::overlays::TexturedQuadFan();
				JetFlame1->Create(2,"cleocopter\\JetFlame1Overlay", "fa2040\\cleocopter\\jetflame2_1.png");
				JetFlame1->AttachModel(LeftJetModel);
				JetFlame1->Scaling = glm::vec3(10, 3, 2);
				JetFlame1->Position = glm::vec3(8.5, 0, 0);
				JetFlame1->Rotation = glm::vec3(0, 0, 0);
				JetFlame1->Visible = 0;

				// add it to overlays manager

				vml::OverlaysManager->Add(JetFlame1);

				// jetflame 2 overlay

				JetFlame2 = new vml::overlays::TexturedQuadFan();
				JetFlame2->Create(2,"cleocopter\\JetFlame2Overlay", "fa2040\\cleocopter\\jetflame2_1.png");
				JetFlame2->AttachModel(RightJetModel);
				JetFlame2->Scaling = glm::vec3(10, 3, 2);
				JetFlame2->Position = glm::vec3(8.5, 0, 0);
				JetFlame2->Rotation = glm::vec3(0, 0, 0);
				JetFlame2->Visible = 0;

				// add it to overlays manager

				vml::OverlaysManager->Add(JetFlame2);

				// rotor blades

				Blades = new vml::overlays::TexturedQuad();
				Blades->Create("cleocopter\\BladesOverlay", "fa2040\\cleocopter\\bladesblurred5.png");
				Blades->AttachModel(RotorModel);
				Blades->Scaling = glm::vec3(1, 1, 1)*40.0f;
				Blades->Position = glm::vec3(0, 0.4f, 0);
				Blades->Rotation = glm::vec3(0, 0, 0);
				Blades->Visible = 0;
		
				// add it to overlays manager

				vml::OverlaysManager->Add(Blades);

				// add colliders
							
				RotorCollider       = Object->AddEllipsoidCollider(RootModel        , glm::vec3(  -6.05f,    2.75f, -0.02f), glm::vec3( 30,  0.8f,  30*2));
				LandingGearCollider = Object->AddEllipsoidCollider(LandingGearModel , glm::vec3(    0.0f,   -1.6f,    0.0f), glm::vec3(  7,     1,  1.5f*2));
				FrontCollider       = Object->AddEllipsoidCollider(RootModel        , glm::vec3(   -1.0f,   -0.5f,    0.0f), glm::vec3( 32,     7,  15*2));

				CreateMissilesObject();
				CreateShardObject();

				// copter starts with landing gear retracted

				LandingGearState = 1;
				LandingGearModel->MoveY(3.0f);
			}

			// ------------------------------------------------------------------------------------
			// blade animation

			void AnimBlade()
			{
				if (Blades->Visible == 0)
				{
					BladeAngularSpeed += BladeAcc*150;
					BladeModel->SetInvisibleToFalse();
					RotorModel->Rotate(glm::vec3(0, BladeAngularSpeed, 0));
					TailBladeModel->Rotate(glm::vec3(0, 0, BladeAngularSpeed*1.5f));
					if (BladeAngularSpeed > 10)
						Blades->Visible = 1;
				//	vml::os::Trace("%f\n", BladeAngularSpeed);
				}
				else
				{
					BladeModel->SetInvisibleToTrue();
					RotorModel->Rotate(glm::vec3(0, BladeAngularSpeed, 0));
					TailBladeModel->Rotate(glm::vec3(0, 0, BladeAngularSpeed*1.5f));

					if (BladeAngularSpeed < 1)
						BladeAngularSpeed += BladeAcc;
				}

			}

			// ------------------------------------------------------------------------------------
			// this function is called when copter is resting on the rescue/repair pad

			void SlowDownBlades()
			{
				if (BladeAngularSpeed > 0)
				{
					BladeAngularSpeed -= BladeAcc*150;
					BladeModel->SetInvisibleToFalse();
					RotorModel->Rotate(glm::vec3(0, BladeAngularSpeed, 0));
					TailBladeModel->Rotate(glm::vec3(0, 0, BladeAngularSpeed*1.5f));
					Blades->Visible = 0;
				}
				else
				{
					// when blade rotation speed is below zero, 
					// we stop them completely to avoid residual 
					// negative angular speed

					BladeAngularSpeed = 0.0f;
				}
			}

			// ------------------------------------------------------------------------------------
			
			void HitAnim(const glm::vec3& impactpoint)
			{
				if (HitAnimState == 0)
				{

					float sign = ((double)rand() / (RAND_MAX)) + 1;

					RootModel->Rotation.y += sign*0.015f*sin(15 * HitAnimCounter*vml::math::DEGTORAD);

					StopBlades();

					HitAnimCounter++;

					if (HitAnimCounter > HitAnimIterations)
					{
						HitAnimState   = 1;
						HitAnimCounter = 0;
						Hit			   = 0;
					}
		
				}
				else if (HitAnimState==1)
				{

					HitAnimCounter++;

					if (HitAnimCounter > HitAnimIterations)
					{

						HitAnimState   = 0;
						HitAnimCounter = 0;
						Hit			   = 1;

//						vml::TexturedSparkEmitter->AddSphereEmitter(24, SparkSize/2 , 10, 5, RootModel->GetPosition(), 2.0, RootModel->GetRightVector(), Elongazion);

					}
				}

			}

			// ------------------------------------------------------------------------------------

			bool IsHit()
			{
				return Hit==1;
			}

			// ------------------------------------------------------------------------------------

			void StopBlades()
			{
				Blades->Visible = 0;
				BladeModel->SetInvisibleToFalse();
				BladeAngularSpeed = 0;
			}

			// ------------------------------------------------------------------------------------

			void ComputeForces(const float Dt)
			{
				vml::math::Force &Ft	  = Object->GetForce();
				vml::math::Force &Fr	  = Object->GetRetroactiveForce();
				glm::vec3  &Velocity	  = Object->GetVelocity();
				glm::vec3  &Accelleration = Object->GetAccelleration();
				float		Mass		  = Object->GetMass()*0.05f;

				Ft.Direction = DirectionVector;

				float denum = sqrtf(Ft.Direction.x*Ft.Direction.x +
									Ft.Direction.y*Ft.Direction.y +
									Ft.Direction.z*Ft.Direction.z);

				if (denum > vml::math::EPSILON)
				{
					denum = 1.0f / denum;

					Ft.Direction.x *= denum;
					Ft.Direction.y *= denum;
					Ft.Direction.z *= denum;
				}

				Fr.Direction = -Velocity;
				
				if (KeyDown)
				{
					Accelleration = Ft.Direction* Ft.Magnitude / Mass + Fr.Magnitude*Fr.Direction / Mass;
				}
				else
				{
					Accelleration = Fr.Magnitude*Fr.Direction / Mass;
				}

				Velocity += Accelleration * Dt;

				RootModel->Move(0.5f*Velocity * Dt);

			}

			// ---------------------------------------------------
			// spark at a specific point
		
			void Spark(const glm::vec3 &position,const glm::vec3& normal)
			{
//				vml::TexturedSparkEmitter->AddSphereEmitter(8, SparkSize, 80, 5, position , 0.1, normal, Elongazion);
				vml::TexturedSparkEmitter->AddSphereEmitter(SparkPoints, SparkSize, SparkSpeed * 20, 10, position, SparkLifeSpan*0.01, normal, Elongazion * 2);
			}
			
			void SparkLow(const glm::vec3 &position, const glm::vec3& normal)
			{
			//	vml::TexturedSparkEmitter->AddSphereEmitter(8, SparkSize*0.1, 10, 5, RootModel->GetPosition(), 2.5, RootModel->GetUpVector(), Elongazion*0.5f);
			}
		
			void SparkRepair(const glm::vec3 &position, const glm::vec3& normal)
			{
			//	vml::TexturedSparkEmitter->AddSphereEmitter(8, SparkSize*0.1 , 10, 0.5, position, 0.5, normal, Elongazion*5.0);
			}
			
			void SetLandedToTrue()
			{
				Landed = true;
			}

			void SetLandedToFalse()
			{
				Landed = false;
			}

			void ShuttingOff()
			{
				ShuttingDown = true;
			}

			void TurningOn()
			{
				ShuttingDown = false;
			}

			void SetBumpFlag(unsigned int val)
			{
				BumpFlag = val;
			}

			bool HasShutDown()
			{
				return RecoverFromShutOff;
			}

			bool IsReplenished()
			{
				return Replenished;
			}

			bool isRefuelled()
			{
				return Refuelled;
			}

			// ---------------------------------------------------
			// ctor / dtor

			CleoCopter()
			{

				// sparks

				SparkSize				= 1;
				SparkPoints				= 24;
				SparkSpeed				= 15;
				SparkSpeedDeviation		= 6;
				SparkPointSize			= 1;
				SparkLifeSpan			= 2.88;
				Elongazion				= 15;

				// heli

				MinimumDamageSpeed		= 10;
				HitAnimIterations		= 100;
				Damping					= 0;
				CruiseForceMagnitude	= 500;
				BoostForceMagnitude	    = 1500;

				// internal

				Alpha					= 0;
				Phi						= 0;
				Theta					= 0;
				PrevAlpha				= 0;
				PrevPhi					= 0;
				PrevTheta				= 0;
				State					= 0;
				dAlpha					= 0;
				dPhi					= 0;
				dTheta					= 0;
				K						= 0;
				TurnSpeed				= 0;
				ClimbSpeed				= 0;
				PitchLimit				= vml::math::PIDIV4 / 2.0f;
				AlphaLimit				= 0;
				AccY					= 0;
				BladeAcc				= 0.00025f;
				BladeAngularSpeed		= 0;
				LandingGearState        = 0;
				BumpFlag				= BUMP_IDLE;
				DirectionState			= 0;
				LastHorzDirectionState	= 0;
				LastVertDirectionState  = 0;
				JetFlameCounter			= 0;
				Object					= nullptr;
				RootModel				= nullptr;
				LandingGearModel		= nullptr;
				RotorModel				= nullptr;
				LeftJetModel			= nullptr;
				RightJetModel			= nullptr;
				CircleModel				= nullptr;
				MissileModel[ 0]		= nullptr;
				MissileModel[ 1]		= nullptr;
				MissileModel[ 2]		= nullptr;
				MissileModel[ 3]		= nullptr;
				MissileModel[ 4]		= nullptr;
				MissileModel[ 5]		= nullptr;
				MissileModel[ 6]		= nullptr;
				MissileModel[ 7]		= nullptr;
				MissileModel[ 8]		= nullptr;
				MissileModel[ 9]		= nullptr;
				MissileModel[10]		= nullptr;
				MissileModel[11]		= nullptr;
				MissileModel[12]		= nullptr;
				MissileModel[13]		= nullptr;
				MissileModel[14]		= nullptr;
				MissileModel[15]		= nullptr;
				Bullet1					= nullptr;
				Bullet2					= nullptr;
				Bullet3					= nullptr;
				Bullet4					= nullptr;
				Bullet5					= nullptr;
				Bullet6					= nullptr;
				Bullet7					= nullptr;
				TailBladeModel			= nullptr;
				BladeModel				= nullptr;
				RadarModel				= nullptr;
				GunModel				= nullptr;
				GunMuzzleFlash			= nullptr;
				RotorCollider			= nullptr;
				LandingGearCollider		= nullptr;
				FrontCollider			= nullptr;
				JetFlame1				= nullptr;
				JetFlame2				= nullptr;
				Blades					= nullptr;
				OpticsModel				= nullptr;
				WindShieldModel0		= nullptr;
				WindShieldModel1		= nullptr;
				GunSupportModel			= nullptr;
				MissileSupportModel		= nullptr;
				Locked					= false;
				Collective				= false;
				KeyDown					= false;
				UpKeyPressed            = false;
				DownKeyPressed          = false;
				LeftKeyPressed          = false;
				RightKeyPressed         = false;
				LandingGearPressed      = false;
				FirePressed             = false;
				LeftShiftPressed        = false;
				RightShiftPressed       = false;
				TabPressed              = false;
				LeftCtrlPressed			= false;
				RightCtrlPressed		= false;
				Landed				    = false;
				ShuttingDown			= false;
				RecoverFromShutOff		= false;
				HitAnimState			= 0;
				HitAnimCounter			= 0;
				Hit						= false;
				Refuelled				= false;
				Replenished				= false;
				Deploying				= false;
			
				Missiles[ 0] = nullptr;
				Missiles[ 1] = nullptr;
				Missiles[ 2] = nullptr;
				Missiles[ 3] = nullptr;
				Missiles[ 4] = nullptr;
				Missiles[ 5] = nullptr;
				Missiles[ 6] = nullptr;
				Missiles[ 7] = nullptr;
				Missiles[ 8] = nullptr;
				Missiles[ 9] = nullptr;
				Missiles[10] = nullptr;
				Missiles[11] = nullptr;
				Missiles[12] = nullptr;
				Missiles[13] = nullptr;
				Missiles[14] = nullptr;
				Missiles[15] = nullptr;

				MissileFlame[ 0] = nullptr;
				MissileFlame[ 1] = nullptr;
				MissileFlame[ 2] = nullptr;
				MissileFlame[ 3] = nullptr;
				MissileFlame[ 4] = nullptr;
				MissileFlame[ 5] = nullptr;
				MissileFlame[ 6] = nullptr;
				MissileFlame[ 7] = nullptr;
				MissileFlame[ 8] = nullptr;
				MissileFlame[ 9] = nullptr;
				MissileFlame[10] = nullptr;
				MissileFlame[11] = nullptr;
				MissileFlame[12] = nullptr;
				MissileFlame[13] = nullptr;
				MissileFlame[14] = nullptr;
				MissileFlame[15] = nullptr;

				SmokeTrails[ 0] = nullptr;
				SmokeTrails[ 1] = nullptr;
				SmokeTrails[ 2] = nullptr;
				SmokeTrails[ 3] = nullptr;
				SmokeTrails[ 4] = nullptr;
				SmokeTrails[ 5] = nullptr;
				SmokeTrails[ 6] = nullptr;
				SmokeTrails[ 7] = nullptr;
				SmokeTrails[ 8] = nullptr;
				SmokeTrails[ 9] = nullptr;
				SmokeTrails[10] = nullptr;
				SmokeTrails[11] = nullptr;
				SmokeTrails[12] = nullptr;
				SmokeTrails[13] = nullptr;
				SmokeTrails[14] = nullptr;
				SmokeTrails[15] = nullptr;

				ParentMatrix = nullptr;
				ChildMatrix = nullptr;

				MissilesFiredCount = 0;
				MissileSpeed	   = 100000;

				Shards[0] = nullptr;
				Shards[1] = nullptr;
				Shards[2] = nullptr;
				Shards[3] = nullptr;

			}

			~CleoCopter()
			{
				for (size_t i = 0; i < 16; ++i)
					if (SmokeTrails[i]) delete SmokeTrails[i];
			}

	};

}
