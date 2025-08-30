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

			float					Alpha;
			float					Phi;
			float					Theta;
			float					PrevAlpha;
			float					PrevPhi;
			float					PrevTheta;
			float					dAlpha;
			float					dPhi;
			float					dTheta;
			float					K;
			float					TurnSpeed;
			float					ClimbSpeed;
			float					PitchLimit;
			float					AlphaLimit;
			float					AccY;
			float					Damping;
			int						State;
			int						DirectionState;
			int						LastHorzDirectionState;
			int						LastVertDirectionState;
			glm::vec3				DirectionVector;
			bool					Collective;
			bool					KeyDown;
			bool					Landed;
			bool					ShuttingDown;
			bool					RecoverFromShutOff;
			bool					HitAnimState;
			int						HitAnimCounter;
			int						HitAnimIterations;
			bool					Hit;
			int						BumpFlag;		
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
			vml::objects::Object3d					  *Object;
			int										   LandingGearState;
			vml::geo3d::collisions::EllipsoidCollider *RotorCollider;
			vml::geo3d::collisions::EllipsoidCollider *LandingGearCollider;
			vml::geo3d::collisions::EllipsoidCollider *FrontCollider;
			bool									   UpKeyPressed;
			bool									   DownKeyPressed;
			bool									   LeftKeyPressed;
			bool									   RightKeyPressed;
			bool									   LandingGearPressed;
			bool									   FirePressed;
			bool									   LeftShiftPressed;
			bool									   RightShiftPressed;
			bool									   TabPressed;
			bool									   LeftCtrlPressed;
			bool									   RightCtrlPressed;
			float									   BladeAcc;
			float									   BladeAngularSpeed;
			float									   MinimumDamageSpeed;
			float									   CruiseForceMagnitude;
			float									   BoostForceMagnitude;
			float									   JetFlameCounter;

			// sparks

			float SparkSize;
			float SparkPoints;
			float SparkSpeed;
			float SparkPointSize;
			float SparkSpeedDeviation;
			float SparkLifeSpan;
			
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

			bool Refuelled;
			bool Replenished;


		public:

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

				float speed = 0.15f * 2;
				float xlimit = -150.0f;

				GunMuzzleFlash->Rotation += glm::vec3(0.125, 0, 0);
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

			void FuckingEmitSparks()
			{
				if (Mtv.HasContactPoints)
				{
					if (Mtv.Collider == RotorCollider)
					{
						vml::TexturedSparkEmitter->AddSphereEmitter(SparkPoints, SparkSize, SparkSpeed, SparkSpeedDeviation, Mtv.ContactPoint, SparkLifeSpan, Mtv.Normal, Elongazion);

						StopBlades();

					}
					else
					{
						if (Object->Force.Magnitude > MinimumDamageSpeed)
						{
							vml::TexturedSparkEmitter->AddSphereEmitter(SparkPoints, SparkSize, SparkSpeed, SparkSpeedDeviation, Mtv.ContactPoint, SparkLifeSpan, Mtv.Normal, Elongazion);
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
				Damping	   = 3;
				f          = deltatime * Damping;
				Theta      = RootModel->Rotation.x;
				Phi        = RootModel->Rotation.y;
				Alpha      = RootModel->Rotation.z;
				K          = 5 * f;
				TurnSpeed  = 180 * vml::math::DEGTORAD * f;
				ClimbSpeed = 0.2f * f;
				AlphaLimit = K * vml::math::PIDIV4;
				da         = K * RootModel->Rotation.x;
				db		   = f * 0.9f;
				*/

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
							
				// bump right
				
				if (BumpFlag == BUMP_RIGHT)
				{
					
			
					RightKeyPressed = 1;
					DirectionState = 1;
					DirectionVector.x = 0;
					DirectionVector.y = 0;
					KeyDown = true;

					RootModel->Rotation.x += 5 * TurnSpeed;
					RootModel->Rotation.y += 0.002f*(RootModel->Rotation.y - vml::math::PI);

					if (RootModel->Rotation.y < -vml::math::DEGTORAD * 20)
					{
						BumpFlag = BUMP_IDLE;
					}

					if (RootModel->Rotation.x > vml::math::PIDIV4)
						RootModel->Rotation.x = vml::math::PIDIV4;

					FuckingEmitSparks();
				
				}

				// bump left

				if (BumpFlag == BUMP_LEFT)
				{
				
					LeftKeyPressed = 1;
					DirectionState = 2;
					DirectionVector.x = 0;
					DirectionVector.y = 0;
					KeyDown = true;

					RootModel->Rotation.x -= 5 * TurnSpeed;
					RootModel->Rotation.y += 0.002f*(RootModel->Rotation.y - vml::math::PI);

					if (RootModel->Rotation.y < -vml::math::DEGTORAD * 20)
					{
						BumpFlag = BUMP_IDLE;
					}

					if (RootModel->Rotation.x < -vml::math::PIDIV4)
						RootModel->Rotation.x = -vml::math::PIDIV4;

			//		vml::os::Trace("rotor collider %f %f %f\n", Mtv.ContactPoint.x,Mtv.ContactPoint.y,Mtv.ContactPoint.z);

					FuckingEmitSparks();
				}

				// bump up

				if (BumpFlag == BUMP_UP)
				{
				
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
						RootModel->Rotation.x += 0.004f;
						if (RootModel->Rotation.x > vml::math::PIDIV4)
							RootModel->Rotation.x = vml::math::PIDIV4;
					}
					else
					{
						RootModel->Rotation.x -= 0.004f;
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
					
					FuckingEmitSparks();
				}

				// bump down

				if (BumpFlag == BUMP_DOWN)
				{
					DownKeyPressed = 1;
					DirectionState = 8;
					DirectionVector.x = 0;
					DirectionVector.y = 0;
					KeyDown = true;

					// add some right to left bump

					if (Object->GetRightVector().x < 0)
					{
						RootModel->Rotation.x += 0.004f;
						if (RootModel->Rotation.x > vml::math::PIDIV4)
							RootModel->Rotation.x = vml::math::PIDIV4;
					}
					else
					{
						RootModel->Rotation.x -= 0.004f;
						if (RootModel->Rotation.x < -vml::math::PIDIV4)
							RootModel->Rotation.x = -vml::math::PIDIV4;
					}
				
					// add pitch

					RootModel->Rotation.y += 0.0025f;

					// limit pitchangle

					if (RootModel->Rotation.y >= PitchLimit)
					{
						RootModel->Rotation.y = PitchLimit;
						BumpFlag = BUMP_IDLE;
					}
					
					FuckingEmitSparks();
				}

				// boost control

				Object->Force.Magnitude = CruiseForceMagnitude;

				JetFlame1->Visible = 0;
				JetFlame2->Visible = 0;

				if (TabPressed)
				{
					// flame animation
					
					float t = JetFlameCounter / 200;
					float f = 0.25f + t * (1 - 0.25);

					if ( f > 1) 	
					{
						JetFlameCounter = 200; 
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

					float t = JetFlameCounter / 200;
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
				
				if (RightKeyPressed && State == 1 && !DownKeyPressed && !UpKeyPressed )
				{
					if (RootModel->Rotation.y > 0)
					{
						RootModel->Rotation.y -= 0.002f*(RootModel->Rotation.y - PitchLimit * 0.5f);
					}
					else
					{
						RootModel->Rotation.y -= 0.0002f*(RootModel->Rotation.y - vml::math::PI - PitchLimit * 0.5f);
					}
				}

				if (LeftKeyPressed && State == 2 && !DownKeyPressed && !UpKeyPressed )
				{
					if (RootModel->Rotation.y > 0)
					{
						RootModel->Rotation.y -= 0.002f*(RootModel->Rotation.y - PitchLimit * 0.5f);
					}
					else
					{
						RootModel->Rotation.y -= 0.0002f*(RootModel->Rotation.y - vml::math::PI - PitchLimit * 0.5f);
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
					
				//	vml::os::Trace("%f\n", y);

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

				if (LandingGearState == 2)
				{
					if (LandingGearModel->GetPosY() < -1.0f)
						LandingGearModel->MoveY(0.001f);
					else LandingGearState = 1;
				}

				if (LandingGearState == 3)
				{
					if (LandingGearModel->GetPosY() > -4.0f)
						LandingGearModel->MoveY(-0.001f);
					else LandingGearState = 0;
				}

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
			
			// -----------------------------------------------------------------------
			//
			/*
			glm::vec3 Transform(const glm::vec3&p, const glm::vec3 &rot)
			{

				float sx = sin(rot.x*vml::math::DEGTORAD);
				float sy = sin(rot.y*vml::math::DEGTORAD);
				float sz = sin(rot.z*vml::math::DEGTORAD);
				float cx = cos(rot.x*vml::math::DEGTORAD);
				float cy = cos(rot.y*vml::math::DEGTORAD);
				float cz = cos(rot.z*vml::math::DEGTORAD);

				// get parent matrix pointer

				float M[16];

				// compute model matrix

				M[0] = (cy*cz);
				M[1] = (cy*sz);
				M[2] = (-sy);
				M[3] = 0;
				M[4] = (sx*sy*cz - cx * sz);
				M[5] = (sx*sy*sz + cx * cz);
				M[6] = (sx*cy);
				M[7] = 0;
				M[8] = (cx*sy*cz + sx * sz);
				M[9] = (cx*sy*sz - sx * cz);
				M[10] = (cx*cy);
				M[11] = 0;
				M[12] = 0;
				M[13] = 0;
				M[14] = 0;
				M[15] = 1;

				glm::vec3 r(p.x*M[0] + p.y*M[4] + p.z*M[8] + M[12],
							p.x*M[1] + p.y*M[5] + p.z*M[9] + M[13],
							p.x*M[2] + p.y*M[6] + p.z*M[10] + M[14]);

				vml::os::Trace("glm::vec3(%f, %f, %f)\n", r.x, r.y, r.z);

				return r;
			}
			*/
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

				Object->Force.Magnitude   = 3.0f;
				Object->ForceRb.Magnitude = 0.2f;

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
				GunMuzzleFlash->Scaling  = glm::vec3(8, 3, 3)*1.5f;
				GunMuzzleFlash->Position = glm::vec3(-9.0f, 0.3f, 0.0f),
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

			}

			// ------------------------------------------------------------------------------------
			// blade animation

			void AnimBlade()
			{
			
				if (Blades->Visible == 0)
				{
					BladeAngularSpeed += BladeAcc;
					BladeModel->SetInvisibleToFalse();
					RotorModel->Rotate(glm::vec3(0, BladeAngularSpeed, 0));
					TailBladeModel->Rotate(glm::vec3(0, 0, BladeAngularSpeed*1.5f));
					if (BladeAngularSpeed > 0.5f)
						Blades->Visible = 1;
				}
				else
				{
					BladeModel->SetInvisibleToTrue();
					RotorModel->Rotate(glm::vec3(0, BladeAngularSpeed, 0));
					TailBladeModel->Rotate(glm::vec3(0, 0, BladeAngularSpeed*1.5f));

					if (BladeAngularSpeed < 0.6f)
						BladeAngularSpeed += BladeAcc;
				}

			}

			// ------------------------------------------------------------------------------------
			// this function is called when copter is resting on the rescue/repair pad

			void SlowDownBlades()
			{
				if (BladeAngularSpeed > 0)
				{
					BladeAngularSpeed -= BladeAcc*2.0f;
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
						HitAnimState = 1;
						HitAnimCounter = 0;
						Hit = 0;
					}
		
				}
				else if (HitAnimState==1)
				{

					HitAnimCounter++;

					if (HitAnimCounter > HitAnimIterations)
					{

						HitAnimState = 0;
						HitAnimCounter = 0;
						Hit = 1;

						vml::TexturedSparkEmitter->AddSphereEmitter(24, SparkSize/2 , 10, 5, RootModel->GetPosition(), 2.0, RootModel->GetRightVector(), Elongazion);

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
				BladeAngularSpeed = 0.1f;
			}

			// ------------------------------------------------------------------------------------

			void ComputeForces(const float Dt)
			{
				vml::math::Force &Ft        = Object->GetForce();
				vml::math::Force &Fr        = Object->GetRetroactiveForce();
				glm::vec3  &Velocity		= Object->GetVelocity();
				glm::vec3  &Accelleration	= Object->GetAccelleration();
				float		Mass			= Object->GetMass();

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
				vml::TexturedSparkEmitter->AddSphereEmitter(8, SparkSize*0.1, 10, 5, position , 0.8, normal, Elongazion);
			}
			
			void SparkLow(const glm::vec3 &position, const glm::vec3& normal)
			{
				vml::TexturedSparkEmitter->AddSphereEmitter(8, SparkSize*0.1, 10, 5, RootModel->GetPosition(), 2.5, RootModel->GetUpVector(), Elongazion*0.5f);
			}
		
			void SparkRepair(const glm::vec3 &position, const glm::vec3& normal)
			{
				vml::TexturedSparkEmitter->AddSphereEmitter(8, SparkSize*0.1 , 10, 0.5, position, 0.5, normal, Elongazion*5.0);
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
				CruiseForceMagnitude	= 10*2.5f;
				BoostForceMagnitude	    = 150;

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
			}

			~CleoCopter()
			{
			}

	};

}
