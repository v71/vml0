#pragma once


namespace fa2040
{
	class RefurbishRobot
	{
		public:

			vml::objects::Object3d	*Object;
			vml::models::Model3d	*RootModel;
			vml::models::Model3d	*MotorModel;
			vml::models::Model3d	*Hinge0Model;
			vml::models::Model3d	*Arm0Model;
			vml::models::Model3d	*Hinge1Model;
			vml::models::Model3d	*Arm1Model;
			vml::models::Model3d	*MissilesModel;
			vml::models::Model3d	*CurrentModel;
			float				     Lenght1;
			float				     Lenght2;
			float					 SquaredLenght1;
			float					 SquaredLenght2;
			float					 Q1, Q2, Q3;
			float					 SQ1, SQ2, SQ3;
			float					 PQ1, PQ2, PQ3;
			float					 SimulationTime;
			float					 SimulationTimeStep;
			int						 State;
			int						 MinDistTargetPoint;
			glm::vec3				 T0;							// first triangle vertex for IK
			glm::vec3				 S0;							// second triangle vertex for IK
			glm::vec3				 H0;							// third triangle vertex for IK
			float					 MissileHolderSpeed0;
			float					 MissileHolderSpeed1;

			// ----------------------------------------------------------

			float safe_acos(double value)
			{
				if (value < -1.0)
				{
					return vml::math::PI;
				}
				else if (value > 1.0)
				{
					return 0;
				}
				else
				{
					return acos(value);
				}
			}

		public:

			// ------------------------------------------------------------------------------------

			void CreateObject(const std::string &gameprojectdir, const std::string &screenname)
			{

				Object = new vml::objects::Object3d(screenname);

				int rendermode = vml::models::Model3d::RENDER_SOLID;
				int lighttype = vml::shaders::GlShaderProgram::PBR_POINT_LIGHT;

				//			rendermode = vml::models::Model3d::RENDER_WIRE;

				float ascale = 1.5f;

				RootModel = Object->AddModel("body",
											"fa2040\\robotarm3\\base.3df",
											glm::vec3(0, 0, 0),
											glm::vec3(0, 0, 0),
											glm::vec3(1, 1, 1),
											rendermode,
											lighttype);

				MotorModel = Object->AddModel("motor",
											"fa2040\\robotarm3\\motor0.3df",
											glm::vec3(-0.1* ascale, 0.75* ascale, 0),
											glm::vec3(0, 0, 0),
											glm::vec3(1.5f, 1.5f, 1.5f),
											rendermode,
											lighttype);

				Hinge0Model = Object->AddModel("hinge0",
											"fa2040\\robotarm3\\hinge0.3df",
											glm::vec3(0.08, 0, 0),
											glm::vec3(0, 0, 0),
											glm::vec3(1.5f, 1.5f, 1.5f),
											rendermode,
											lighttype);

				Arm0Model = Object->AddModel("arm0",
											"fa2040\\robotarm3\\arm0.3df",
											glm::vec3(1 * ascale, 0 * ascale, 2 * ascale),
											glm::vec3(0, 0, 0),
											glm::vec3(1.5* 1.5f, 1.5* 1.5, 1.5* 1.5f),
											rendermode,
											lighttype);

				Hinge1Model = Object->AddModel("hinge1",
											"fa2040\\robotarm3\\hinge0.3df",
											glm::vec3(-0.76* ascale, 0.09* ascale, 2 * ascale),
											glm::vec3(0, 0, 0),
											glm::vec3(0.8* ascale, 0.8* ascale, 0.8* ascale),
											rendermode,
											lighttype);

				Arm1Model = Object->AddModel("arm1",
											"fa2040\\robotarm3\\armmissile1.3df",
											glm::vec3(-0.08* ascale, 0.01* ascale, 1.42* ascale),			// for spike
											glm::vec3(0, 0, 0),
											glm::vec3(1.5f, 1.5f, 1.5f),
											rendermode,
											lighttype);

				MissilesModel = Object->AddModel("missiles","fa2040\\robotarm3\\missiles5.3df",
												glm::vec3(0.093* ascale, 0.053* ascale, 1.93* ascale),			// for spike
												glm::vec3(0, 0, 0),
												glm::vec3(1.5, 1.5, 1.5),
												rendermode,
												lighttype);

				// link models

				Object->Link("body", "motor");
				Object->Link("motor", "hinge0");
				Object->Link("hinge0", "arm0");
				Object->Link("arm0", "hinge1");
				Object->Link("hinge1", "arm1");
				Object->Link("arm1", "missiles");

				// finalize object

				float scale = 5.0f;

				Object->Finalize(glm::vec3(0, 0, 0), glm::vec3(0, 0, 0), glm::vec3(scale, scale, scale));

				//	Object->DropToFloor();

				vml::ObjectManager->Add(Object);

				// generate angles
				// if you need to regenerate angles for target positions, uncomment this

				Object->GetRootModel()->SetPosition(-55 * ascale, 6 * ascale, 0 * ascale);

				// set to rest pose

				PQ1 = 0;
				PQ2 = -2.159720;
				PQ3 =  2.671239;
	//			PQ3 = 175 * vml::math::DEGTORAD;

				//	PQ1 = 35 * vml::math::DEGTORAD;

				RootModel->SetPitchAngle(PQ1 * vml::math::RADTODEG);
				Hinge0Model->SetYawAngle(PQ2 * vml::math::RADTODEG);
				Hinge1Model->SetYawAngle(PQ3 * vml::math::RADTODEG);
				Object->Transform();
				Lenght1 = glm::length(Hinge0Model->GetTransformedPosition() - Hinge1Model->GetTransformedPosition());
				//			Lenght2 = glm::length(Arm1Model->GetBoundingBoxExtents())*0.7f;
				Lenght2 = 34.468697* 0.65f;			// lenght of second arm for spike

				SquaredLenght1 = Lenght1 * Lenght1;
				SquaredLenght2 = Lenght2 * Lenght2;

				State = 0;
				SimulationTime = 0;

				Q1 = PQ1;
				Q2 = PQ2;
				Q3 = PQ3;

				//		Object->GetRootModel()->SetPosition(PlaceHolder[1].x, PlaceHolder[1].y+6, PlaceHolder[1].z);

			}

			// ----------------------------------------------------------

			void Controller(vml::views::View *view, fa2040::LowPolyModel *lpmodel, float &PlaceHolderAngle, float &PlaceHolderSpeed, bool &rotateplaceholders)
			{
				// 10,24
				// 17 ,3
				// 9,22

				int FirstTargetPoint  = 10;
				int SecondTargetPoint = 24;

				if (State == 1)
				{
					glm::vec3 c0 = GetRootModel()->GetTransformedPosition();
					glm::vec3 u0 = c0 - lpmodel->TransformedTargetPosition[FirstTargetPoint];
					glm::vec3 u1 = c0 - lpmodel->TransformedTargetPosition[SecondTargetPoint];

					if (u0.x*u0.x + u0.y*u0.y + u0.z*u0.z < u1.x*u1.x + u1.y*u1.y + u1.z*u1.z)
						MinDistTargetPoint = FirstTargetPoint;
					else
						MinDistTargetPoint = SecondTargetPoint;
					
					State = 2;
				}

				if (State == 2)
				{
				
					glm::vec3 rf0 = lpmodel->TransformedTargetPosition[MinDistTargetPoint];
					glm::vec3 c0 = GetRootModel()->GetTransformedPosition();
					glm::vec3 v = lpmodel->Right;
					glm::vec3 u = glm::normalize(c0 - rf0);

					if (MinDistTargetPoint == SecondTargetPoint) v *= -1.0f;

					float dp = glm::dot(u, v);

					if (dp < 0)
						PlaceHolderAngle += PlaceHolderSpeed;
					else
						PlaceHolderAngle -= PlaceHolderSpeed;

					if (dp > -PlaceHolderSpeed && dp < PlaceHolderSpeed)
					{
						State = 3;
					}

					rotateplaceholders = 1;
				}
								
				if (State == 3)
				{
					
					H0 = Hinge0Model->GetTransformedPosition();

					// dotproduct between targetpoint and starting point to orient base to
					// target point

					T0 = lpmodel->TransformedTargetPosition[MinDistTargetPoint];

					// check if point is reachable

					glm::vec3 u = H0 - T0;

					float dp = glm::dot(glm::normalize(u), Hinge0Model->GetRightVector());

					if (dp > 0)
					{
						Q1 -= PlaceHolderSpeed;
					}
					else if (dp < 0)
					{
						Q1 += PlaceHolderSpeed;
					}

					if (dp > -PlaceHolderSpeed && dp < PlaceHolderSpeed)
					{
						State = 4;

						glm::vec3 n = RootModel->GetUpVector();

						// projection of t0 on the plane passing by h0 with n normal
						// the point is called s0 , thus forming the triangle
						// ho,to,so, of which we are going to ocmpute the angles
						// q2 and q3 for inverse kinematic

						float t = glm::dot(u, n);

						S0 = T0 + t * n;

						// compute angles base on tiangle described by H0,T0,S0

						float X = glm::length(S0 - H0);
						float Y = glm::length(S0 - T0);
						float D = sqrtf(X * X + Y * Y);
						float beta = safe_acos((D * D + SquaredLenght1 - SquaredLenght2) / 2 / D / Lenght1);
						float atn = atan(Y / X);

						//	vml::os::Trace("%f\n", t);

						if (t > 0)
							Q2 = atn - beta;
						else
							Q2 = -atn - beta;

						Q3 = vml::math::PI - safe_acos((SquaredLenght1 + SquaredLenght2 - D * D) / 2 / Lenght1 / Lenght2);

						// init simulation step

						SimulationTime = 0;

						//			vml::os::Trace("%f %f\n", SQ2*vml::math::RADTODEG, SQ3*vml::math::RADTODEG );

					}

					RootModel->SetPitchAngle(Q1 * vml::math::RADTODEG);

					//				vml::DebugRender.DrawLine(H0, T0, vml::colors::Yellow, vml::colors::Yellow, view);
					
				}


				if (State == 4)
				{
					
					// PQ2,PQ3 are rest pose angles

					float q2 = PQ2 + SimulationTime * (Q2 - PQ2);
					float q3 = PQ3 + SimulationTime * (Q3 - PQ3);

					Hinge0Model->SetYawAngle(q2 * vml::math::RADTODEG);
					Hinge1Model->SetYawAngle(q3 * vml::math::RADTODEG);

					if (MinDistTargetPoint == FirstTargetPoint)
					{
						if (MissilesModel->GetYaw() > -vml::math::PIDIV2)
							MissilesModel->SetYawAngle(-SimulationTime * MissileHolderSpeed0* vml::math::RADTODEG);
					}
					else
					 if (MinDistTargetPoint == SecondTargetPoint)
					 {
						if (MissilesModel->GetYaw() < vml::math::PIDIV2)
							MissilesModel->SetYawAngle(-SimulationTime * MissileHolderSpeed0* vml::math::RADTODEG);
					 }

					SimulationTime += SimulationTimeStep;

					// if simulationtime is >1 , then we have moved to the
					// target position

					if (SimulationTime > 1)
					{
						State = 5;
						SQ2 = q2;
						SQ3 = q3;
						SimulationTime = 0;
					}
					
				}

				if (State == 5)
				{
					
					if (MinDistTargetPoint == FirstTargetPoint)
					{
						MissilesModel->SetPitchAngle(-SimulationTime * MissileHolderSpeed0* vml::math::RADTODEG);
						SimulationTime += SimulationTimeStep;
						if (MissilesModel->GetPitch() < -vml::math::PIDIV2)
						{
							SimulationTime = 0;
							State = 6;
						}
					}
					else
						if (MinDistTargetPoint == SecondTargetPoint)
						{
							MissilesModel->SetPitchAngle(SimulationTime * MissileHolderSpeed0* vml::math::RADTODEG);
							SimulationTime += SimulationTimeStep;
							if (MissilesModel->GetPitch() > vml::math::PIDIV2)
							{
								SimulationTime = 0;
								State = 6;
							}
						}
				}

				if (State == 6)
				{
					
					if (MinDistTargetPoint == FirstTargetPoint)
					{
						MissilesModel->SetRollAngle(-SimulationTime * MissileHolderSpeed1* vml::math::RADTODEG);
						SimulationTime += SimulationTimeStep;
						if (MissilesModel->GetRoll() < -vml::math::PIMUL2)
						{
							State = 7;
							SimulationTime = 0;
							MissilesModel->SetRollAngle(0);
						}
					}
					else
						if (MinDistTargetPoint == SecondTargetPoint)
						{
							MissilesModel->SetRollAngle(SimulationTime * MissileHolderSpeed1* vml::math::RADTODEG);
							SimulationTime += SimulationTimeStep;
							if (MissilesModel->GetRoll() > vml::math::PIMUL2)
							{
								State = 7;
								SimulationTime = 0;
								MissilesModel->SetRollAngle(0);
							}
						}
				}

				if (State == 7)
				{
					
					if (MinDistTargetPoint == FirstTargetPoint)
					{
						MissilesModel->SetPitchAngle(-90 + SimulationTime * MissileHolderSpeed0* vml::math::RADTODEG);
						SimulationTime += SimulationTimeStep;
						if (MissilesModel->GetPitch() > 0)
						{
							SimulationTime = 0;
							State = 8;
						}
					}
					else
						if (MinDistTargetPoint == SecondTargetPoint)
						{
							MissilesModel->SetPitchAngle(90 - SimulationTime * MissileHolderSpeed0* vml::math::RADTODEG);
							SimulationTime += SimulationTimeStep;

							if (MissilesModel->GetPitch() < 0)
							{
								SimulationTime = 0;
								State = 8;
							}
						}
						
				}

				if (State == 8)
				{
						Q2 = PQ2;
						Q3 = PQ3;

						float q2 = SQ2 + SimulationTime * (Q2 - SQ2);
						float q3 = SQ3 + SimulationTime * (Q3 - SQ3);

						Hinge0Model->SetYawAngle(q2 * vml::math::RADTODEG);
						Hinge1Model->SetYawAngle(q3 * vml::math::RADTODEG);

						if (MinDistTargetPoint == FirstTargetPoint)
						{
							if (MissilesModel->GetYaw() < 0)
								MissilesModel->SetYawAngle(-90 + SimulationTime * MissileHolderSpeed0* vml::math::RADTODEG);
						}
						else
							if (MinDistTargetPoint == SecondTargetPoint)
							{
								if (MissilesModel->GetYaw() < vml::math::PIMUL2)
									MissilesModel->SetYawAngle(270 + SimulationTime * MissileHolderSpeed0* vml::math::RADTODEG);
							}

						SimulationTime += SimulationTimeStep;

						if (SimulationTime > 1)
						{
							State = 9;
							SimulationTime = 0;
							MissilesModel->SetYawAngle(0);
							MissilesModel->SetPitchAngle(0);
							MissilesModel->SetRollAngle(0);
							MinDistTargetPoint = -1;
						}
				}
			
			//	vml::os::Trace("%d\n", State);

			}

			// ----------------------------------------------------------

			vml::models::Model3d *GetRootModel() const 
			{
				return RootModel; 
			}

			int GetState() const
			{
				return State;
			}

			void SetInitialPosition(const glm::vec3 &p)
			{
				RootModel->SetPosition(p);
			}

			void SetInitialRootAngle(float rad)
			{
				Q1 = rad;
				RootModel->SetPitchAngle(Q1 * vml::math::RADTODEG);
				PQ1 = Q1;
			}

			void Start()
			{
				State = 1;
			}
			
			void Idle()
			{
				State = 0;
			}

			bool HasEnded()
			{
				return State == 9;
			}

			// ----------------------------------------------------------
			// ctor / dtor

			RefurbishRobot()
			{

				Object = nullptr;
				RootModel = nullptr;
				MotorModel = nullptr;
				Hinge0Model = nullptr;
				Arm0Model = nullptr;
				Hinge1Model = nullptr;
				Arm1Model = nullptr;
				MissilesModel = nullptr;
				CurrentModel = nullptr;
				Lenght1 = 0;
				Lenght2 = 0;
				SquaredLenght1 = Lenght1 * Lenght1;
				SquaredLenght2 = Lenght2 * Lenght2;
				Q1 = 0.0f;
				Q2 = 0.0f;
				Q3 = 0.0f;
				SQ1 = 0.0f;
				SQ2 = 0.0f;
				SQ3 = 0.0f;
				PQ1 = 0.0f;
				PQ2 = 0.0f;
				PQ3 = 0.0f;
				SimulationTime = 0.0f;
				SimulationTimeStep = 0.00125f * 4;
				State = 0;
				MinDistTargetPoint = -1;
				MissileHolderSpeed0 = 0.5f;
				MissileHolderSpeed1 = 1.0f;
			}

			~RefurbishRobot()
			{
			}

	};
}
