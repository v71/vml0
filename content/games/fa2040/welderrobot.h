#pragma once


namespace fa2040
{

	class WelderRobot
	{
		public:

			vml::objects::Object3d	*Object;
			vml::models::Model3d	*RootModel;
			vml::models::Model3d	*MotorModel;
			vml::models::Model3d	*Hinge0Model;
			vml::models::Model3d	*Arm0Model;
			vml::models::Model3d	*Hinge1Model;
			vml::models::Model3d	*Arm1Model;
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
			std::clock_t		     ClockStart;
			float					 StopTimeIntervalOn;
			int						 MinDistTargetPoint;
			glm::vec3				 T0;							// first triangle vertex for IK
			glm::vec3				 S0;							// second triangle vertex for IK
			glm::vec3				 H0;							// third triangle vertex for IK
			float					 RangeHandicapp;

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

			float BaseSpeed;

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
											  glm::vec3(-0.1* ascale, 0.75* ascale, 0 * ascale),
											  glm::vec3(0, 0, 0),
											  glm::vec3(1 * ascale, 1 * ascale, 1 * ascale),
											  rendermode,
											  lighttype);

				Hinge0Model = Object->AddModel("hinge0",
											   "fa2040\\robotarm3\\hinge0.3df",
											   glm::vec3(0.08* ascale, 0 * ascale, 0 * ascale),
											   glm::vec3(0, 0, 0),
											   glm::vec3(1 * ascale, 1 * ascale, 1 * ascale),
											   rendermode,
									 		   lighttype);

				Arm0Model = Object->AddModel("arm0",
											 "fa2040\\robotarm3\\arm0.3df",
											 glm::vec3(1 * ascale, 0 * ascale, 2 * ascale),
											 glm::vec3(0, 0, 0),
											 glm::vec3(1.5* ascale, 1.5* ascale, 1.5* ascale),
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
											 "fa2040\\robotarm3\\arm1_2_spike.3df",
											 //							glm::vec3( -0.08, 0.01, 1.78),			// for welding
											 glm::vec3(-0.08* ascale, 0.01* ascale, 1.42* ascale),			// for spike
											 glm::vec3(0, 0, 0),
											 glm::vec3(1 * ascale, 1 * ascale, 1 * ascale),
											 rendermode,
											 lighttype);

				// link models

				Object->Link("body", "motor");
				Object->Link("motor", "hinge0");
				Object->Link("hinge0", "arm0");
				Object->Link("arm0", "hinge1");
				Object->Link("hinge1", "arm1");

				// finalize object

				float scale = 5.0f;

				Object->Finalize(glm::vec3(0, 0, 0), glm::vec3(0, 0, 0), glm::vec3(scale, scale, scale));

				Object->GetRootModel()->SetPosition(-55, 6, 10);

				//	Object->DropToFloor();

				vml::ObjectManager->Add(Object);

				// generate angles
				// if you need to regenerate angles for target positions, uncomment this

				Object->GetRootModel()->SetPosition(-55, 6, 0);

				// set to rest pose

				PQ1 = 0;
				PQ2 = -2.159720;
				PQ3 =  2.671239;
			//	PQ3 = 175*vml::math::DEGTORAD;

				//	PQ1 = 35 * vml::math::DEGTORAD;

				RootModel->SetPitchAngle(PQ1 * vml::math::RADTODEG);
				Hinge0Model->SetYawAngle(PQ2 * vml::math::RADTODEG);
				Hinge1Model->SetYawAngle(PQ3 * vml::math::RADTODEG);
				Object->Transform();
				Lenght1 = glm::length(Hinge0Model->GetTransformedPosition() - Hinge1Model->GetTransformedPosition()) ;	// the added value is used to avoid unreachabel epoints
				Lenght2 = (34.468697+5) * 0.7f;			// lenght of second arm for spike

				SquaredLenght1 = Lenght1 * Lenght1;
				SquaredLenght2 = Lenght2 * Lenght2;

				State = 0;
				SimulationTime = 0;

				Q1 = PQ1;
				Q2 = PQ2;
				Q3 = PQ3;

			}

			// ----------------------------------------------------------
			// for each surface , check if vertices have been already visited
			// if not, flag them visited and check if they are reachable
			// for the robot

			bool FindNearestPointFromVisibleSurfaces(const glm::vec3 &q0, fa2040::LowPolyModel *lpmodel,vml::views::View *view)
			{

				// base position

				H0 = Hinge0Model->GetTransformedPosition();

				// set all points to non visited

				for (size_t i = 0; i < lpmodel->TargetPositionCount; ++i)
					lpmodel->TargetVisited[i] = 0;

				// store minimum distance

				float dmin = FLT_MAX;

				MinDistTargetPoint = -1;

				// for each surface

				for (size_t i = 0; i < lpmodel->SurfacesCount; ++i)
				{
					// for each surface check if the surface is facing the robot

					if (glm::dot(q0 - lpmodel->TransformedTargetPosition[lpmodel->Surfaces[i].x], lpmodel->SurfaceNormal[i]) > 0)
					{
	//					DrawSurface(i, view);

						int i0 = lpmodel->Surfaces[i].x;
						int i1 = lpmodel->Surfaces[i].y;
						int i2 = lpmodel->Surfaces[i].z;

				//		vml::DebugRender.DrawTriangle(TargetPosition[i0], TargetPosition[i1], TargetPosition[i2], vml::colors::Red, view);

						if (!lpmodel->TargetVisited[i0]) lpmodel->TargetVisited[i0] = 1;
						if (!lpmodel->TargetVisited[i1]) lpmodel->TargetVisited[i1] = 1;
						if (!lpmodel->TargetVisited[i2]) lpmodel->TargetVisited[i2] = 1;

						if (lpmodel->TargetVisited[i0])
						{
							if (!lpmodel->TargetRepaired[i0])
							{
								glm::vec3 u = H0 - lpmodel->TransformedTargetPosition[i0];

								float lenght = u.x*u.x + u.y*u.y + u.z*u.z+ RangeHandicapp;

								if (lenght < SquaredLenght1 + SquaredLenght2 + 2 * Lenght1*Lenght2)
								{
									if (lenght < dmin) { dmin = lenght; MinDistTargetPoint = i0; }

									//	vml::DebugRender.DrawPoint(TargetPosition[i0], vml::colors::Blue, view);
								}
				//				else
				//				{
				//					vml::DebugRender.DrawPoint(TargetPosition[i0], vml::colors::Black, view);
				//				}
							}
						}

						if (lpmodel->TargetVisited[i1])
						{
							if (!lpmodel->TargetRepaired[i1])
							{
								glm::vec3 u = H0 - lpmodel->TransformedTargetPosition[i1];

								float lenght = u.x*u.x + u.y*u.y + u.z*u.z+ RangeHandicapp;

								if (lenght < SquaredLenght1 + SquaredLenght2 + 2 * Lenght1*Lenght2)
								{
									if (lenght < dmin) { dmin = lenght; MinDistTargetPoint = i1; }

									//	vml::DebugRender.DrawPoint(TargetPosition[i1], vml::colors::Blue, view);
								}
					//			else
					//			{
					//				vml::DebugRender.DrawPoint(TargetPosition[i1], vml::colors::Black, view);
					//			}
							}
						}

						if (lpmodel->TargetVisited[i2])
						{
							if (!lpmodel->TargetRepaired[i2])
							{
								glm::vec3 u = H0 - lpmodel->TransformedTargetPosition[i2];

								float lenght = u.x*u.x + u.y*u.y + u.z*u.z+RangeHandicapp;

								if (lenght < SquaredLenght1 + SquaredLenght2 + 2 * Lenght1*Lenght2)
								{
									if (lenght < dmin) { dmin = lenght; MinDistTargetPoint = i2; }

									//		vml::DebugRender.DrawPoint(TargetPosition[i2], vml::colors::Blue, view);
								}
						//		else
						//		{
						//			vml::DebugRender.DrawPoint(TargetPosition[i2], vml::colors::Black, view);
						//		}
							}
						}

					}
				}

				if (MinDistTargetPoint!=-1)
				{
				//	for (size_t i = 0; i < TargetPositionCount; ++i)
				//	{
				//		if (i != MinDistTargetPoint)
				//		{
					//		vml::DebugRender.DrawPoint(TargetPosition[i], vml::colors::Black, view);
				//		}
				//		else
				//		{
				//			vml::DebugRender.DrawPoint(TargetPosition[i], vml::colors::Yellow, view);
				//		}
				//	}

					return true;
				}

				return false;

			}

			// ----------------------------------------------------------
			
			void Controller(vml::views::View *view, fa2040::LowPolyModel *lpmodel, float &PlaceHolderAngle, float &PlaceHolderSpeed, bool &rotateplaceholders)
			{
				
				if (State == 1)
				{
					if (FindNearestPointFromVisibleSurfaces(Arm1Model->GetTransformedPosition(),lpmodel,view))
					{
						State = 2;
					}
					else
					{
						// all points from this positon have beem fixed

					//	vml::os::Trace("Rep : %d / %d : %f \n", lpmodel->AreAllPointsRepaired(90),lpmodel->TargetPositionCount, 
					//						(float)lpmodel->AreAllPointsRepaired(90)*100/(float)lpmodel->TargetPositionCount);

						if (!lpmodel->AreAllPointsRepaired())
						{
							State = 5;
						}
						else
						{
							State = 6;
						}

					}
				}
				
				if (State == 2)
				{
					H0 = Hinge0Model->GetTransformedPosition();

					// dotproduct between targetpoint and starting point to orient base to
					// target point

					T0 = lpmodel->TransformedTargetPosition[MinDistTargetPoint];

					glm::vec3 u=glm::normalize(H0 - T0);

					float dp = glm::dot(u, Hinge0Model->GetRightVector());

					if (dp > 0)
					{
						Q1 -= BaseSpeed;
					}
					else if (dp < 0)
					{
						Q1 += BaseSpeed;
					}

					if (dp > -BaseSpeed  && dp < BaseSpeed )
					{
						State = 3;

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
				
				if (State == 3)
				{

					// PQ2,PQ3 are rest pose angles

					float q2 = PQ2 + SimulationTime * (Q2 - PQ2);
					float q3 = PQ3 + SimulationTime * (Q3 - PQ3);

					Hinge0Model->SetYawAngle(q2 * vml::math::RADTODEG);
					Hinge1Model->SetYawAngle(q3 * vml::math::RADTODEG);

					SimulationTime += SimulationTimeStep;

					if (SimulationTime > 1)
					{
						ClockStart = std::clock();
						State = 4;
						SQ2 = q2;
						SQ3 = q3;
						SimulationTime = 0;
					}
				}

				if (State == 4)
				{
					if ((std::clock() - ClockStart) / (double)CLOCKS_PER_SEC > StopTimeIntervalOn)
					{
						Q2 = PQ2;
						Q3 = PQ3;

						float q2 = SQ2 + SimulationTime * (Q2 - SQ2);
						float q3 = SQ3 + SimulationTime * (Q3 - SQ3);

						Hinge0Model->SetYawAngle(q2 * vml::math::RADTODEG);
						Hinge1Model->SetYawAngle(q3 * vml::math::RADTODEG);

						//				vml::os::Trace("%f %f %f\n", q2, q3, SimulationTime);
						
						SimulationTime += SimulationTimeStep;

						if (SimulationTime > 1)
						{
							State = 1;
							SimulationTime = 0;
							lpmodel->TargetRepaired[MinDistTargetPoint] = 1;
							MinDistTargetPoint = -1;
						}
					}
				}

				if (State == 5)
				{
			//		vml::os::Trace("Repaired all points form this position\n");
					
					if (Q1 > PQ1)
					{
						Q1 -= BaseSpeed;
					}
					else
					{
						Q1 += BaseSpeed;
					}

					if (fabs(Q1 - PQ1) < BaseSpeed)
					{
						State = 1;
						SimulationTime = 0;
						MinDistTargetPoint = -1;
						rotateplaceholders = 1;
						lpmodel->ResetVisited();
					}

					RootModel->SetPitchAngle(Q1 * vml::math::RADTODEG);

				//	vml::os::Trace("%f %f\n", Q1*vml::math::RADTODEG, PQ1*vml::math::RADTODEG);
				
				}

				/*
				for (size_t i = 0; i < lpmodel->TargetPositionCount; ++i)
				{
					if (lpmodel->TargetRepaired[i])
						vml::DebugRender.DrawPoint(lpmodel->TransformedTargetPosition[i], vml::colors::Green, view);
					else
						vml::DebugRender.DrawPoint(lpmodel->TransformedTargetPosition[i], vml::colors::Red, view);
				}
				*/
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

			bool HasEnded() const
			{
				return State == 6;
			}

			const glm::vec3 &GetLastRepairedPoint() const
			{
				return T0;
			}

			// ----------------------------------------------------------

			void ForceRestPose()
			{
				State = 8;
				SimulationTime = 0;
			}

			// ----------------------------------------------------------
			// ctor / dtor

			WelderRobot()
			{
				RootModel          =  nullptr;
				MotorModel         =  nullptr;
				Hinge0Model        =  nullptr;
				Arm0Model          =  nullptr;
				Hinge1Model        =  nullptr;
				Arm1Model          =  nullptr;
				CurrentModel       =  nullptr;
				Lenght1            =  0.0f;
				Lenght2            =  0.0f;
				SquaredLenght1     =  0.0f;
				SquaredLenght2     =  0.0f;
				Q1			       =  0.0f;
				Q2			       =  0.0f;
				Q3			       =  0.0f;
				SQ1			       =  0.0f;
				SQ2			       =  0.0f;
				SQ3			       =  0.0f;
				PQ1			       =  0.0f;
				PQ2			       =  0.0f;
				PQ3			       =  0.0f;
				SimulationTime     =  0.0f;
				SimulationTimeStep =  0.005f*2;
				BaseSpeed		   =  0.005f;
				StopTimeIntervalOn =  0.15f;
				MinDistTargetPoint = -1;
				State			   =  0;
				RangeHandicapp	   = 1000;
			}

			~WelderRobot()
			{
			}

	};

}

