#pragma once


#include "lowpolycopter.h"
#include "welderrobot.h"
#include "refuellerrobot.h"
#include "refurbishrobot.h"

///////////////////////////////////////////////////////////////////////////////////////////

namespace fa2040
{

	class RepairHub
	{
		private:
			
			// models

			vml::objects::Object3d *Object;
			vml::models::Model3d   *RootModel;
			vml::models::Model3d   *HoleModel;
			vml::models::Model3d   *BridgeModel;
			vml::models::Model3d   *PadModel;
			vml::models::Model3d   *RailsModel;
			vml::models::Model3d   *Rosone0Model;
			vml::models::Model3d   *Rosone1Model;
			vml::models::Model3d   *Rosone2Model;
			vml::models::Model3d   *PilonModel;
			vml::models::Model3d   *CamHolderModel;
			vml::models::Model3d   *CamModel;
			vml::models::Model3d   *BrokenWallModel;

			vml::octree::OctreeCollisionSurface  CollisionSurfaces[32];
			vml::geo3d::collisions::MTV		    *MTVSArray;
			int									 MTVSs;
			int									 MTVSCount;

			glm::vec3							 Points[256];
			glm::vec3							 RPoints[256];
			int								     PointsCount;
			int									 SurfacesCount;

			fa2040::LowPolyModel				 LowPolyModel;
			fa2040::WelderRobot					 WelderRobot0;
			fa2040::RefuellerRobot				 RefuellerRobot;
			fa2040::RefurbishRobot				 RefurbishRobot;

			// hit animation control

			bool    HitAnimState;
			int		HitAnimCounter;
			int		HitAnimIterations;
			float	HitSpeedLimit;

			float	PlaceHolderAngle;
			float	PlaceHolderDistance;
			float   PlaceHolderSpeed;
			int		RobotState;
			float	AngleToRotate;
			
			bool    IsLowPoyTransformed;

			vml::overlays::TexturedCone  *LaserFlash;
			int LaserAnimState;
			float AnimFactor;
			float LaserOpeningSpeed;
			float LaserClosingSpeed;
			float LaserRotationSpeed;

			int			 State;				// unboarding finite state machine
			std::clock_t ClockStart;
			int			 ScientistDroppedIndex;

			// -------------------------------------------------------------------

			void CreateCollisionSurfaces(float scale)
			{
				// 28 points

				PointsCount = 0;
				Points[PointsCount++] = glm::vec3((  -8.216060)*scale, (  13.019417)*scale, ( -16.512236)*scale);		// 0
				Points[PointsCount++] = glm::vec3((  -6.310180)*scale, (  22.618317)*scale, (  16.523067)*scale);		// 1
				Points[PointsCount++] = glm::vec3((  -6.310180)*scale, (  22.618317)*scale, ( -16.512236)*scale);		// 2
				Points[PointsCount++] = glm::vec3((   0.998321)*scale, (   5.464347)*scale, (  16.523067)*scale);		// 3
				Points[PointsCount++] = glm::vec3((  -7.064879)*scale, (   5.464347)*scale, ( -16.512236)*scale);		// 4
				Points[PointsCount++] = glm::vec3((   0.998321)*scale, (   5.464347)*scale, ( -16.512236)*scale);		// 5
				Points[PointsCount++] = glm::vec3((   0.998321)*scale, (   0.924667)*scale, ( -16.512236)*scale);		// 6
				Points[PointsCount++] = glm::vec3(( -18.456629)*scale, (   0.859704)*scale, ( -16.512236)*scale);		// 7
				Points[PointsCount++] = glm::vec3((   0.998321)*scale, (   0.924667)*scale, (  16.523067)*scale);		// 8
				Points[PointsCount++] = glm::vec3(( -34.013279)*scale, (   0.928005)*scale, ( -16.512236)*scale);		// 9
				Points[PointsCount++] = glm::vec3(( -27.903580)*scale, (   0.924668)*scale, (  16.523067)*scale);		// 10
				Points[PointsCount++] = glm::vec3(( -27.903580)*scale, (   0.924668)*scale, ( -16.512236)*scale);		// 11
				Points[PointsCount++] = glm::vec3(( -27.141479)*scale, (  -3.397743)*scale, ( -16.512236)*scale);		// 12
				Points[PointsCount++] = glm::vec3(( -33.915581)*scale, (  -3.354873)*scale, (  16.523067)*scale);		// 13
				Points[PointsCount++] = glm::vec3(( -33.915581)*scale, (  -3.354873)*scale, ( -16.512236)*scale);		// 14
				Points[PointsCount++] = glm::vec3((  -6.353379)*scale, ( -14.248682)*scale, (  16.483366)*scale);		// 15
				Points[PointsCount++] = glm::vec3(( -27.141479)*scale, (  -3.397743)*scale, (  16.523067)*scale);		// 16
				Points[PointsCount++] = glm::vec3((  -6.353379)*scale, ( -22.586082)*scale, ( -16.551935)*scale);		// 17
				Points[PointsCount++] = glm::vec3((  -6.353379)*scale, ( -14.248682)*scale, ( -16.551935)*scale);		// 18
				Points[PointsCount++] = glm::vec3(( -34.013279)*scale, (   0.928005)*scale, (  16.523067)*scale);		// 19
				Points[PointsCount++] = glm::vec3((  -7.064879)*scale, (   5.464347)*scale, (  16.523067)*scale);		// 20
				Points[PointsCount++] = glm::vec3((  -8.216060)*scale, (  13.019417)*scale, (  16.523067)*scale);		// 21
				Points[PointsCount++] = glm::vec3(( -18.456629)*scale, (   0.859704)*scale, (  16.523067)*scale);		// 22
				Points[PointsCount++] = glm::vec3((  -6.353379)*scale, ( -22.585983)*scale, (  16.483366)*scale);		// 23
				Points[PointsCount++] = glm::vec3((   4.689820)*scale, (  22.618317)*scale, (  16.523067)*scale);		// 24
				Points[PointsCount++] = glm::vec3((   4.689820)*scale, (  22.618317)*scale, ( -16.512236)*scale);		// 25
				Points[PointsCount++] = glm::vec3((   4.646621)*scale, ( -22.586082)*scale, ( -16.551935)*scale);		// 26
				Points[PointsCount++] = glm::vec3((   4.646621)*scale, ( -22.585983)*scale, (  16.483366)*scale);		// 27

				float f = -2.5*scale;

				Points[ 7].x += f;
				Points[22].x += f;
				Points[11].x -= f;
				Points[10].x -= f;

			//	vml::DebugRender.DrawPoint(RPoints[7], vml::colors::Red, view);
			//	vml::DebugRender.DrawPoint(RPoints[22], vml::colors::Blue, view);

			//	vml::DebugRender.DrawPoint(RPoints[11], vml::colors::Green, view);
			//	vml::DebugRender.DrawPoint(RPoints[10], vml::colors::Yellow, view);

				SurfacesCount = 0;
				CollisionSurfaces[SurfacesCount].P0 = Points[ 0]; CollisionSurfaces[SurfacesCount].P1 = Points[ 1]; CollisionSurfaces[SurfacesCount].P2 = Points[ 2]; SurfacesCount++;	// 0
				CollisionSurfaces[SurfacesCount].P0 = Points[ 0]; CollisionSurfaces[SurfacesCount].P1 = Points[21]; CollisionSurfaces[SurfacesCount].P2 = Points[ 1]; SurfacesCount++;  // 1
				CollisionSurfaces[SurfacesCount].P0 = Points[ 3]; CollisionSurfaces[SurfacesCount].P1 = Points[ 4]; CollisionSurfaces[SurfacesCount].P2 = Points[ 5]; SurfacesCount++;  // 2
				CollisionSurfaces[SurfacesCount].P0 = Points[ 3]; CollisionSurfaces[SurfacesCount].P1 = Points[20]; CollisionSurfaces[SurfacesCount].P2 = Points[ 4]; SurfacesCount++;  // 3
				CollisionSurfaces[SurfacesCount].P0 = Points[ 6]; CollisionSurfaces[SurfacesCount].P1 = Points[ 3]; CollisionSurfaces[SurfacesCount].P2 = Points[ 5]; SurfacesCount++;  // 4
				CollisionSurfaces[SurfacesCount].P0 = Points[ 6]; CollisionSurfaces[SurfacesCount].P1 = Points[ 8]; CollisionSurfaces[SurfacesCount].P2 = Points[ 3]; SurfacesCount++;  // 5
				CollisionSurfaces[SurfacesCount].P0 = Points[ 7]; CollisionSurfaces[SurfacesCount].P1 = Points[ 8]; CollisionSurfaces[SurfacesCount].P2 = Points[ 6]; SurfacesCount++;  // 6
				CollisionSurfaces[SurfacesCount].P0 = Points[ 7]; CollisionSurfaces[SurfacesCount].P1 = Points[22]; CollisionSurfaces[SurfacesCount].P2 = Points[ 8]; SurfacesCount++;  // 7
				CollisionSurfaces[SurfacesCount].P0 = Points[ 9]; CollisionSurfaces[SurfacesCount].P1 = Points[10]; CollisionSurfaces[SurfacesCount].P2 = Points[11]; SurfacesCount++;  // 8
				CollisionSurfaces[SurfacesCount].P0 = Points[ 9]; CollisionSurfaces[SurfacesCount].P1 = Points[19]; CollisionSurfaces[SurfacesCount].P2 = Points[10]; SurfacesCount++;  // 9
				CollisionSurfaces[SurfacesCount].P0 = Points[12]; CollisionSurfaces[SurfacesCount].P1 = Points[13]; CollisionSurfaces[SurfacesCount].P2 = Points[14]; SurfacesCount++;  // 10
				CollisionSurfaces[SurfacesCount].P0 = Points[12]; CollisionSurfaces[SurfacesCount].P1 = Points[16]; CollisionSurfaces[SurfacesCount].P2 = Points[13]; SurfacesCount++;  // 11
				CollisionSurfaces[SurfacesCount].P0 = Points[12]; CollisionSurfaces[SurfacesCount].P1 = Points[15]; CollisionSurfaces[SurfacesCount].P2 = Points[16]; SurfacesCount++;  // 12
				CollisionSurfaces[SurfacesCount].P0 = Points[12]; CollisionSurfaces[SurfacesCount].P1 = Points[18]; CollisionSurfaces[SurfacesCount].P2 = Points[15]; SurfacesCount++;  // 13
				CollisionSurfaces[SurfacesCount].P0 = Points[17]; CollisionSurfaces[SurfacesCount].P1 = Points[15]; CollisionSurfaces[SurfacesCount].P2 = Points[18]; SurfacesCount++;  // 14
				CollisionSurfaces[SurfacesCount].P0 = Points[17]; CollisionSurfaces[SurfacesCount].P1 = Points[23]; CollisionSurfaces[SurfacesCount].P2 = Points[15]; SurfacesCount++;  // 15
				CollisionSurfaces[SurfacesCount].P0 = Points[14]; CollisionSurfaces[SurfacesCount].P1 = Points[19]; CollisionSurfaces[SurfacesCount].P2 = Points[ 9]; SurfacesCount++;  // 16
				CollisionSurfaces[SurfacesCount].P0 = Points[14]; CollisionSurfaces[SurfacesCount].P1 = Points[13]; CollisionSurfaces[SurfacesCount].P2 = Points[19]; SurfacesCount++;  // 17
				CollisionSurfaces[SurfacesCount].P0 = Points[20]; CollisionSurfaces[SurfacesCount].P1 = Points[ 0]; CollisionSurfaces[SurfacesCount].P2 = Points[ 4]; SurfacesCount++;  // 18
				CollisionSurfaces[SurfacesCount].P0 = Points[20]; CollisionSurfaces[SurfacesCount].P1 = Points[21]; CollisionSurfaces[SurfacesCount].P2 = Points[ 0]; SurfacesCount++;  // 19
				CollisionSurfaces[SurfacesCount].P0 = Points[11]; CollisionSurfaces[SurfacesCount].P1 = Points[22]; CollisionSurfaces[SurfacesCount].P2 = Points[ 7]; SurfacesCount++;  // 20
				CollisionSurfaces[SurfacesCount].P0 = Points[11]; CollisionSurfaces[SurfacesCount].P1 = Points[10]; CollisionSurfaces[SurfacesCount].P2 = Points[22]; SurfacesCount++;  // 21
				CollisionSurfaces[SurfacesCount].P0 = Points[ 1]; CollisionSurfaces[SurfacesCount].P1 = Points[24]; CollisionSurfaces[SurfacesCount].P2 = Points[ 2]; SurfacesCount++;  // 22
				CollisionSurfaces[SurfacesCount].P0 = Points[ 2]; CollisionSurfaces[SurfacesCount].P1 = Points[24]; CollisionSurfaces[SurfacesCount].P2 = Points[25]; SurfacesCount++;  // 23
				CollisionSurfaces[SurfacesCount].P0 = Points[17]; CollisionSurfaces[SurfacesCount].P1 = Points[27]; CollisionSurfaces[SurfacesCount].P2 = Points[23]; SurfacesCount++;  // 24
				CollisionSurfaces[SurfacesCount].P0 = Points[17]; CollisionSurfaces[SurfacesCount].P1 = Points[26]; CollisionSurfaces[SurfacesCount].P2 = Points[27]; SurfacesCount++;  // 25
				
				for ( size_t i=0; i< SurfacesCount; ++i)
					CollisionSurfaces[i].N = glm::normalize(glm::cross(CollisionSurfaces[i].P1 - CollisionSurfaces[i].P0, CollisionSurfaces[i].P2 - CollisionSurfaces[i].P0));

			}

		public:

			// -------------------------------------------------------------------
			// getters

			vml::objects::Object3d	   *Get3DObject()			const { return Object; }
			vml::models::Model3d	   *GetRootModel()			const { return RootModel; }
			vml::models::Model3d	   *GetHoleModel()			const { return HoleModel; }
			vml::models::Model3d	   *GetBridgeModel()		const { return BridgeModel; }
			vml::models::Model3d	   *GetPadModel()			const { return PadModel; }
			vml::models::Model3d	   *GetRailsModel()			const { return RailsModel; }
			vml::models::Model3d	   *GetRosone0Model()		const { return Rosone0Model; }
			vml::models::Model3d	   *GetRosone1Model()		const { return Rosone1Model; }
			vml::models::Model3d	   *GetRosone2Model()		const { return Rosone2Model; }
			vml::models::Model3d	   *GetPilonModel()			const { return PilonModel; }
			vml::models::Model3d	   *GetCamHolderModel()		const { return CamHolderModel; }
			vml::models::Model3d	   *GetCamModel()			const { return CamModel; }
			vml::models::Model3d	   *GetBrokenWallModel()	const { return BrokenWallModel; }

			// -------------------------------------------------------------------

			void CreateObject(const std::string &gameprojectdir, const std::string &screenname)
			{

				float f = 5.0f;

				Object = new vml::objects::Object3d(screenname);

				int rendermode = vml::models::Model3d::RENDER_SOLID;
				int lighttype = vml::shaders::GlShaderProgram::PBR_POINT_LIGHT;

			//	rendermode = vml::models::Model3d::RENDER_WIRE;

				RootModel = Object->AddModel("root",
											 "fa2040\\repairhub\\plate.3df",
											 glm::vec3(0, 0, 0),
											 glm::vec3(0, 0, 0),
											 glm::vec3(1, 1, 1),
											 rendermode,
											 lighttype);

				HoleModel = Object->AddModel("hole",
											 "fa2040\\repairhub\\bighole2.3df",
											 glm::vec3(-3.0f / f, 1.0f / f, 19.0f / f),
											 glm::vec3(0, 0, 0),
											 glm::vec3(1, 1, 1),
											 rendermode,
											 lighttype);

				BridgeModel = Object->AddModel("bridge",
											  "fa2040\\repairhub\\bridge3.3df",
											  glm::vec3(-3.0f / f, -6.0 / f, 28.0 / f),
											  glm::vec3(0, 0, 0),
											  glm::vec3(1, 1, 1),
											  rendermode,
											  lighttype);

				PadModel = Object->AddModel("pad",
											"fa2040\\repairhub\\pad.3df",
											glm::vec3(0 / f, 8 / f, 63 / f),
											glm::vec3(0, 0, 0),
											glm::vec3(1.05, 1.05, 1.05),
											rendermode,
											lighttype);

				RailsModel = Object->AddModel("rails",
											  "fa2040\\repairhub\\handrails.3df",
											  glm::vec3(0 / f, 9 / f, 16.5 / f),
											  glm::vec3(0, 0, 0),
											  glm::vec3(1, 1, 1),
											  rendermode,
											  lighttype);

				Rosone0Model = Object->AddModel("rosone0",
												"fa2040\\repairhub\\rosone.3df",
												glm::vec3(-3.0f / f, -64.0 / f, 4.0 / f),
												glm::vec3(0, 0, 0),
												glm::vec3(1, 1, 1),
												rendermode,
												lighttype);

				Rosone1Model = Object->AddModel("rosone1",
												"fa2040\\repairhub\\rosone.3df",
												glm::vec3(-0 / f, -11.3 / f, 63 / f),
												glm::vec3(90, 0, 0),
												glm::vec3(1, 1, 1),
												rendermode,
												lighttype);

				Rosone2Model = Object->AddModel("rosone2",
												"fa2040\\repairhub\\rosone.3df",
												glm::vec3(-0 / f, 64.0 / f, 3 / f),
												glm::vec3(0, 0, 0),
												glm::vec3(1, 1, 1),
												rendermode,
												lighttype);

				PilonModel = Object->AddModel("pilon",
											  "fa2040\\repairhub\\pilon.3df",
											  glm::vec3(-3.0 / f, -(45.0-4) / f, 50 / f),
											  glm::vec3(0, 0, 0),
											  glm::vec3(1, 1, 1),
											  rendermode,
											  lighttype);

				CamHolderModel = Object->AddModel("camholder",
												  "fa2040\\repairhub\\camholder.3df",
												  glm::vec3(0 / f, 0 / f, 8.0 / f),
												  glm::vec3(0, 0, 0),
												  glm::vec3(1, 1, 1),
												  rendermode,
												  lighttype);

				CamModel = Object->AddModel("cam",
											"fa2040\\repairhub\\cam.3df",
											glm::vec3(0 / f, 0 / f, 1.0 / f),
											glm::vec3(0, 0, 0),
											glm::vec3(1, 1, 1),
											rendermode,
											lighttype);

				BrokenWallModel = Object->AddModel("brokenwall",
												   "fa2040\\repairhub\\brokenwall3.3df",
												   glm::vec3(0 / f, 0 / f, -25 / f),
												   glm::vec3(0, 0, 0),
												   glm::vec3(1, 1, 1),
												   rendermode,
												   lighttype);

				// attach each object to each other

				Object->Link("root", "hole");
				Object->Link("root", "bridge");
				Object->Link("bridge", "pad");
				Object->Link("bridge", "rails");
				Object->Link("root", "rosone0");
				Object->Link("root", "rosone2");
				Object->Link("root", "pilon");
				Object->Link("bridge", "rosone1");
				Object->Link("rosone2", "camholder");
				Object->Link("camholder", "cam");
				Object->Link("root", "brokenwall");

				// finalize object

				Object->Finalize(glm::vec3(0, 0, 0), glm::vec3(0, -90, 0), glm::vec3(1, 1, 1));
				Object->Scale(f);

				//				HoleModel->UnlockPosition();
				//				BridgeModel->UnlockPosition();
				//				InnerCollarModel->UnlockPosition();
				//				SemiPadModel0->UnlockPosition();
				//				SemiPadModel1->UnlockPosition();
				//				SemiPadModel2->UnlockPosition();
				//				SemiPadModel3->UnlockPosition();
				//				PadModel->UnlockPosition();
				//				RailsModel->UnlockPosition();
				//				Rosone0Model->UnlockPosition();
				//				PilonModel->UnlockPosition();
				//				Rosone1Model->UnlockPosition();
				//				Rosone2Model->UnlockPosition();
				//				CamHolderModel->UnlockPosition();
				//				CamModel->UnlockPosition();
				//				BrokenWallModel->UnlockPosition();

				//Object->SetAABoundingBoxToTrue();

				vml::ObjectManager->Add(Object);

				//  add colliders

				CreateCollisionSurfaces(f);

				MTVSs = SurfacesCount;
				MTVSArray = new vml::geo3d::collisions::MTV[MTVSs];
				MTVSCount = 0;

				// create lowpoly model for cleocopter
				// this is the reference modeel for repair robots

				LowPolyModel.Init();
			
				// create repair robots

				RefuellerRobot.CreateObject(gameprojectdir , "RefuellerRobot");
				WelderRobot0.CreateObject(gameprojectdir   , "WelderRobot0");
				RefurbishRobot.CreateObject(gameprojectdir , "RefurbishRobot");
				
				// laser cone
				
				float s = 150;

				LaserFlash = new vml::overlays::TexturedCone();
				LaserFlash->Create(16,"rephub\\scanninglaser", "fa2040\\cleocopter\\laser3.png");
				LaserFlash->AttachModel(CamModel);
				LaserFlash->Scaling = glm::vec3(1, 0, s);
				LaserFlash->Position = glm::vec3(0, 0, s/2);
				LaserFlash->Rotation = glm::vec3(0, 0, 0);
				LaserFlash->Visible = 1;
				LaserFlash->UsePivot = 0;

				// add it to overlays manager

				vml::OverlaysManager->Add(LaserFlash);

				LaserAnimState = 0;
			}

			// -------------------------------------------------------------------

			void DrawCollisionSurfaces(vml::views::View *view)
			{

				glm::vec3 offset = BrokenWallModel->GetTransformedPosition();

				for (size_t i = 0; i < PointsCount; ++i)
				{
					RPoints[i].x = Points[i].x + offset.x;
					RPoints[i].y = Points[i].y + offset.y;
					RPoints[i].z = Points[i].z + offset.z;
				}
				
				CollisionSurfaces [0].P0 = RPoints[ 0]; CollisionSurfaces[ 0].P1 = RPoints[ 1]; CollisionSurfaces[ 0].P2 = RPoints[ 2];
				CollisionSurfaces[ 1].P0 = RPoints[ 0]; CollisionSurfaces[ 1].P1 = RPoints[21]; CollisionSurfaces[ 1].P2 = RPoints[ 1];
				CollisionSurfaces[ 2].P0 = RPoints[ 3]; CollisionSurfaces[ 2].P1 = RPoints[ 4]; CollisionSurfaces[ 2].P2 = RPoints[ 5];
				CollisionSurfaces[ 3].P0 = RPoints[ 3]; CollisionSurfaces[ 3].P1 = RPoints[20]; CollisionSurfaces[ 3].P2 = RPoints[ 4];
				CollisionSurfaces[ 4].P0 = RPoints[ 6]; CollisionSurfaces[ 4].P1 = RPoints[ 3]; CollisionSurfaces[ 4].P2 = RPoints[ 5];
				CollisionSurfaces[ 5].P0 = RPoints[ 6]; CollisionSurfaces[ 5].P1 = RPoints[ 8]; CollisionSurfaces[ 5].P2 = RPoints[ 3];
				CollisionSurfaces[ 6].P0 = RPoints[ 7]; CollisionSurfaces[ 6].P1 = RPoints[ 8]; CollisionSurfaces[ 6].P2 = RPoints[ 6];
				CollisionSurfaces[ 7].P0 = RPoints[ 7]; CollisionSurfaces[ 7].P1 = RPoints[22]; CollisionSurfaces[ 7].P2 = RPoints[ 8];
				CollisionSurfaces[ 8].P0 = RPoints[ 9]; CollisionSurfaces[ 8].P1 = RPoints[10]; CollisionSurfaces[ 8].P2 = RPoints[11];
				CollisionSurfaces[ 9].P0 = RPoints[ 9]; CollisionSurfaces[ 9].P1 = RPoints[19]; CollisionSurfaces[ 9].P2 = RPoints[10];
				CollisionSurfaces[10].P0 = RPoints[12]; CollisionSurfaces[10].P1 = RPoints[13]; CollisionSurfaces[10].P2 = RPoints[14];
				CollisionSurfaces[11].P0 = RPoints[12]; CollisionSurfaces[11].P1 = RPoints[16]; CollisionSurfaces[11].P2 = RPoints[13];
				CollisionSurfaces[12].P0 = RPoints[12]; CollisionSurfaces[12].P1 = RPoints[15]; CollisionSurfaces[12].P2 = RPoints[16];
				CollisionSurfaces[13].P0 = RPoints[12]; CollisionSurfaces[13].P1 = RPoints[18]; CollisionSurfaces[13].P2 = RPoints[15];
				CollisionSurfaces[14].P0 = RPoints[17]; CollisionSurfaces[14].P1 = RPoints[15]; CollisionSurfaces[14].P2 = RPoints[18];
				CollisionSurfaces[15].P0 = RPoints[17]; CollisionSurfaces[15].P1 = RPoints[23]; CollisionSurfaces[15].P2 = RPoints[15];
				CollisionSurfaces[16].P0 = RPoints[14]; CollisionSurfaces[16].P1 = RPoints[19]; CollisionSurfaces[16].P2 = RPoints[ 9];
				CollisionSurfaces[17].P0 = RPoints[14]; CollisionSurfaces[17].P1 = RPoints[13]; CollisionSurfaces[17].P2 = RPoints[19];
				CollisionSurfaces[18].P0 = RPoints[20]; CollisionSurfaces[18].P1 = RPoints[ 0]; CollisionSurfaces[18].P2 = RPoints[ 4];
				CollisionSurfaces[19].P0 = RPoints[20]; CollisionSurfaces[19].P1 = RPoints[21]; CollisionSurfaces[19].P2 = RPoints[ 0];
				CollisionSurfaces[20].P0 = RPoints[11]; CollisionSurfaces[20].P1 = RPoints[22]; CollisionSurfaces[20].P2 = RPoints[ 7];
				CollisionSurfaces[21].P0 = RPoints[11]; CollisionSurfaces[21].P1 = RPoints[10]; CollisionSurfaces[21].P2 = RPoints[22];
				CollisionSurfaces[22].P0 = RPoints[ 1]; CollisionSurfaces[22].P1 = RPoints[24]; CollisionSurfaces[22].P2 = RPoints[ 2];
				CollisionSurfaces[23].P0 = RPoints[ 2]; CollisionSurfaces[23].P1 = RPoints[24]; CollisionSurfaces[23].P2 = RPoints[25];
				CollisionSurfaces[24].P0 = RPoints[17]; CollisionSurfaces[24].P1 = RPoints[27]; CollisionSurfaces[24].P2 = RPoints[23];
				CollisionSurfaces[25].P0 = RPoints[17]; CollisionSurfaces[25].P1 = RPoints[26]; CollisionSurfaces[25].P2 = RPoints[27];
							
				for(size_t i=0; i<SurfacesCount; ++i)
					vml::DebugRender.DrawWireTriangle(view,CollisionSurfaces[i].P0, CollisionSurfaces[i].P1, CollisionSurfaces[i].P2, vml::colors::DarkOrange);
	
				/*
				size_t i;
				i = 20;
				vml::DebugRender.DrawWireTriangle(CollisionSurfaces[i].P0, CollisionSurfaces[i].P1, CollisionSurfaces[i].P2, vml::colors::DarkOrange, view);
				i = 21;
				vml::DebugRender.DrawWireTriangle(CollisionSurfaces[i].P0, CollisionSurfaces[i].P1, CollisionSurfaces[i].P2, vml::colors::DarkOrange, view);

				vml::DebugRender.DrawPoint(RPoints[ 7], vml::colors::Red, view);
				vml::DebugRender.DrawPoint(RPoints[22], vml::colors::Blue, view);

				vml::DebugRender.DrawPoint(RPoints[11], vml::colors::Green, view);
				vml::DebugRender.DrawPoint(RPoints[10], vml::colors::Yellow, view);
				*/
			}

			// ----------------------------------------------------------------
			// find node(s) the players is in

			bool ResolvePlayerCollisions(vml::views::View *view, fa2040::CleoCopter *player)
			{

				//	DrawCollisionSurfaces(view);

				// if players is outside bounding sphere rephub , exit

				glm::vec3 p0 = player->GetRootModel()->GetPosition();
				glm::vec3 v = p0 - Object->GetBoundingBoxCenter();
				float rp = player->Get3DObject()->GetRadius() + Object->GetRadius();
				float dist = v.x * v.x + v.y * v.y + v.z * v.z;
				
				if (dist - rp * rp > 0)
				{
					// exit if copter is out of range and 
					// shut off id cam

					LaserFlash->Scaling.y = AnimFactor;

					if (AnimFactor > 0)
					{
						AnimFactor -= LaserClosingSpeed;
					}
					else
					{
						LaserFlash->Visible = 0;
						AnimFactor = 0;
					}

					return 0;
				}

				// id cam follows player

				glm::vec3 p1 = CamModel->GetTransformedPosition();
				v = p1 - p0;
				float denum = sqrtf(v.x*v.x + v.y*v.y + v.z*v.z);
				if (denum > -vml::math::EPSILON && denum < vml::math::EPSILON)
					denum = vml::math::EPSILON;
				float dp = acos(v.x / denum);
				if (v.y < 0) dp = -dp;
				
				CamModel->SetYawAngle(dp*vml::math::RADTODEG);

				//	vml::DebugRender.DrawLine(p0, p1, vml::colors::Red, vml::colors::Red, view);
				//	vml::DebugRender.DrawSphere(Object->GetBoundingBoxCenter(), Object->GetRadius() * 2, vml::colors::Red, view);
				//	vml::DebugRender.DrawSphere(player->GetRootModel(), vml::colors::Gray, view);

				// if geometry is blocking the player and id cam ,
				// then shut cam off

				int intrcount = 0;
				bool found = false;

				for (size_t i = 0; i < SurfacesCount && !found ; ++i)
				{
					glm::vec3 p;
					float t;

					if (vml::geo3d::intersections::LineTriangleIntr(CollisionSurfaces[i].P0, CollisionSurfaces[i].P1, CollisionSurfaces[i].P2, p0, p1, p, t))
					{
						intrcount++;
					}

					if (intrcount > 1)
					{
						found = true;
					}
				}

				if (!found)
				{
					LaserFlash->Visible = 1;
					LaserFlash->Scaling.y = AnimFactor;
					LaserFlash->Rotation.z += LaserRotationSpeed;
					
					if (AnimFactor < 1)
					{
						AnimFactor += LaserOpeningSpeed;
					}
				}
				else
				{
					LaserFlash->Scaling.y = AnimFactor;
					
					if (AnimFactor > 0)
					{
						AnimFactor -= LaserClosingSpeed;
					}
					else
					{
						LaserFlash->Visible = 0;
						AnimFactor = 0;
					}
				}

				// perform collision against copter and collision surfaces

				glm::vec3 offset = BrokenWallModel->GetTransformedPosition();

				RPoints[ 0] = Points[ 0] + offset;
				RPoints[ 1] = Points[ 1] + offset;
				RPoints[ 2] = Points[ 2] + offset;
				RPoints[ 3] = Points[ 3] + offset;
				RPoints[ 4] = Points[ 4] + offset;
				RPoints[ 5] = Points[ 5] + offset;
				RPoints[ 6] = Points[ 6] + offset;
				RPoints[ 7] = Points[ 7] + offset;
				RPoints[ 8] = Points[ 8] + offset;
				RPoints[ 9] = Points[ 9] + offset;
				RPoints[10] = Points[10] + offset;
				RPoints[11] = Points[11] + offset;
				RPoints[12] = Points[12] + offset;
				RPoints[13] = Points[13] + offset;
				RPoints[14] = Points[14] + offset;
				RPoints[15] = Points[15] + offset;
				RPoints[16] = Points[16] + offset;
				RPoints[17] = Points[17] + offset;
				RPoints[18] = Points[18] + offset;
				RPoints[19] = Points[19] + offset;
				RPoints[20] = Points[20] + offset;
				RPoints[21] = Points[21] + offset;
				RPoints[22] = Points[22] + offset;
				RPoints[23] = Points[23] + offset;
				RPoints[24] = Points[24] + offset;
				RPoints[25] = Points[25] + offset;
				RPoints[26] = Points[26] + offset;
				RPoints[27] = Points[27] + offset;
			
				CollisionSurfaces[ 0].P0 = RPoints[ 0]; CollisionSurfaces[ 0].P1 = RPoints[ 1]; CollisionSurfaces[ 0].P2 = RPoints[ 2];
				CollisionSurfaces[ 1].P0 = RPoints[ 0]; CollisionSurfaces[ 1].P1 = RPoints[21]; CollisionSurfaces[ 1].P2 = RPoints[ 1];
				CollisionSurfaces[ 2].P0 = RPoints[ 3]; CollisionSurfaces[ 2].P1 = RPoints[ 4]; CollisionSurfaces[ 2].P2 = RPoints[ 5];
				CollisionSurfaces[ 3].P0 = RPoints[ 3]; CollisionSurfaces[ 3].P1 = RPoints[20]; CollisionSurfaces[ 3].P2 = RPoints[ 4];
				CollisionSurfaces[ 4].P0 = RPoints[ 6]; CollisionSurfaces[ 4].P1 = RPoints[ 3]; CollisionSurfaces[ 4].P2 = RPoints[ 5];
				CollisionSurfaces[ 5].P0 = RPoints[ 6]; CollisionSurfaces[ 5].P1 = RPoints[ 8]; CollisionSurfaces[ 5].P2 = RPoints[ 3];
				CollisionSurfaces[ 6].P0 = RPoints[ 7]; CollisionSurfaces[ 6].P1 = RPoints[ 8]; CollisionSurfaces[ 6].P2 = RPoints[ 6];
				CollisionSurfaces[ 7].P0 = RPoints[ 7]; CollisionSurfaces[ 7].P1 = RPoints[22]; CollisionSurfaces[ 7].P2 = RPoints[ 8];
				CollisionSurfaces[ 8].P0 = RPoints[ 9]; CollisionSurfaces[ 8].P1 = RPoints[10]; CollisionSurfaces[ 8].P2 = RPoints[11];
				CollisionSurfaces[ 9].P0 = RPoints[ 9]; CollisionSurfaces[ 9].P1 = RPoints[19]; CollisionSurfaces[ 9].P2 = RPoints[10];
				CollisionSurfaces[10].P0 = RPoints[12]; CollisionSurfaces[10].P1 = RPoints[13]; CollisionSurfaces[10].P2 = RPoints[14];
				CollisionSurfaces[11].P0 = RPoints[12]; CollisionSurfaces[11].P1 = RPoints[16]; CollisionSurfaces[11].P2 = RPoints[13];
				CollisionSurfaces[12].P0 = RPoints[12]; CollisionSurfaces[12].P1 = RPoints[15]; CollisionSurfaces[12].P2 = RPoints[16];
				CollisionSurfaces[13].P0 = RPoints[12]; CollisionSurfaces[13].P1 = RPoints[18]; CollisionSurfaces[13].P2 = RPoints[15];
				CollisionSurfaces[14].P0 = RPoints[17]; CollisionSurfaces[14].P1 = RPoints[15]; CollisionSurfaces[14].P2 = RPoints[18];
				CollisionSurfaces[15].P0 = RPoints[17]; CollisionSurfaces[15].P1 = RPoints[23]; CollisionSurfaces[15].P2 = RPoints[15];
				CollisionSurfaces[16].P0 = RPoints[14]; CollisionSurfaces[16].P1 = RPoints[19]; CollisionSurfaces[16].P2 = RPoints[ 9];
				CollisionSurfaces[17].P0 = RPoints[14]; CollisionSurfaces[17].P1 = RPoints[13]; CollisionSurfaces[17].P2 = RPoints[19];
				CollisionSurfaces[18].P0 = RPoints[20]; CollisionSurfaces[18].P1 = RPoints[ 0]; CollisionSurfaces[18].P2 = RPoints[ 4];
				CollisionSurfaces[19].P0 = RPoints[20]; CollisionSurfaces[19].P1 = RPoints[21]; CollisionSurfaces[19].P2 = RPoints[ 0];
				CollisionSurfaces[20].P0 = RPoints[11]; CollisionSurfaces[20].P1 = RPoints[22]; CollisionSurfaces[20].P2 = RPoints[ 7];
				CollisionSurfaces[21].P0 = RPoints[11]; CollisionSurfaces[21].P1 = RPoints[10]; CollisionSurfaces[21].P2 = RPoints[22];
				CollisionSurfaces[22].P0 = RPoints[ 1]; CollisionSurfaces[22].P1 = RPoints[24]; CollisionSurfaces[22].P2 = RPoints[ 2];
				CollisionSurfaces[23].P0 = RPoints[ 2]; CollisionSurfaces[23].P1 = RPoints[24]; CollisionSurfaces[23].P2 = RPoints[25];
				CollisionSurfaces[24].P0 = RPoints[17]; CollisionSurfaces[24].P1 = RPoints[27]; CollisionSurfaces[24].P2 = RPoints[23];
				CollisionSurfaces[25].P0 = RPoints[17]; CollisionSurfaces[25].P1 = RPoints[26]; CollisionSurfaces[25].P2 = RPoints[27];
				
				for (size_t i = 0; i < SurfacesCount; ++i)
					CollisionSurfaces[i].Visited = 0;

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

			//	for (size_t i = 0; i < SurfacesCount; ++i)
			//		vml::DebugRender.DrawWireTriangle(CollisionSurfaces[i].P0, CollisionSurfaces[i].P1, CollisionSurfaces[i].P2, vml::colors::DarkOrange, view);
			//	vml::DebugRender.DrawTriangle(CollisionSurfaces[20].P0, CollisionSurfaces[20].P1, CollisionSurfaces[20].P2, vml::colors::Yellow, view);
			//	vml::DebugRender.DrawTriangle(CollisionSurfaces[21].P0, CollisionSurfaces[21].P1, CollisionSurfaces[21].P2, vml::colors::Yellow, view);
				
				int lastsurface = -1;

				MTVSCount = 0;

				vml::geo3d::collisions::EllipsoidCollider *collider = nullptr;

				vml::objects::Object3d *object = player->Get3DObject();

				// check collison between colliders and every collision surfaces

				for (size_t j = 0; j < object->GetEllipsoidCollidersCount(); ++j)
				{
					
					collider = object->GetEllipsoidCollider(j);

					//	vml::DebugRender.DrawColliderEllipsoid(collider, view);
					
					// axis oriented used to compute collision detection
					// ellipsoid has the same axis whose object is 
					// attached to 

					glm::vec3 pos   = collider->GetPosition();
					glm::vec3 right = collider->GetRightVector();
					glm::vec3 up    = collider->GetUpVector();
					glm::vec3 fwd   = collider->GetForwardVector();
					glm::vec3 radii = collider->GetRadii();
					
					for (size_t i = 0; i < SurfacesCount; ++i)
					{
			
						// test surface if its nto visited

						if (!CollisionSurfaces[i].Visited)
						{
				
							// clean mtv

							mtv.Distance         = 0.0f;
							mtv.Normal           = glm::vec3(0, 0, 0);
							mtv.ContactPoint     = glm::vec3(0, 0, 0);
							mtv.SurfaceNormal    = glm::vec3(0, 0, 0);
							mtv.HasContactPoints = false;

							//		vml::DebugRender.DrawTriangle(CollisionSurfaces[i].P0, CollisionSurfaces[i].P1, CollisionSurfaces[i].P2, vml::colors::Red, view);

							// ellipsoid triangle collision

							if (vml::geo3d::collisions::TriangleEllipsoidCollision(pos, right, up, fwd,
																					radii,
																					CollisionSurfaces[i].P0,
																					CollisionSurfaces[i].P1,
																					CollisionSurfaces[i].P2,
																					CollisionSurfaces[i].N,
																					mtv))
							{
									//	if (MTVSCount > SurfacesCount)
									//		vml::os::Error("Exceeded mtvs count");

									//	vml::DebugRender.DrawColliderEllipsoid(collider, view);

									//	vml::DebugRender.DrawTriangle(CollisionSurfaces[i].P0,
									//								  CollisionSurfaces[i].P1,
									//								  CollisionSurfaces[i].P2,
									//								  vml::colors::Yellow,
									//								  view);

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

				for (size_t i = 0; i < SurfacesCount; ++i)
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

					Velocity = mtv.SurfaceNormal *  glm::length(Velocity) * object->GetRestitutionFactor()*0.9f;

//					Velocity.x = 0.0f;
					Velocity.z = 0.0f;

					// if copter lands on surfaces 20 or 21 then it has landed
					// at the deployment spot
										
					if (lastsurface == 20 || lastsurface == 21)
					{
						Velocity.x = 0.0f;

						if (player->IsLAndingGearUp())
						{
							if (mtv.Collider == player->GetLandingGearCollider())
							{
								if (speed < HitSpeedLimit)
								{
									player->ShuttingOff();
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
						}
						else
						{
							if (speed > HitSpeedLimit)
							{
								if (mtv.SurfaceNormal.x > 0) player->SetBumpFlag(fa2040::CleoCopter::BUMP_RIGHT);
								if (mtv.SurfaceNormal.x < 0) player->SetBumpFlag(fa2040::CleoCopter::BUMP_LEFT);
								if (mtv.SurfaceNormal.y > 0) player->SetBumpFlag(fa2040::CleoCopter::BUMP_UP);
								if (mtv.SurfaceNormal.y < 0) player->SetBumpFlag(fa2040::CleoCopter::BUMP_DOWN);
							}
						}
					}
					else
					{
						if (speed > HitSpeedLimit)
						{
							if (mtv.SurfaceNormal.x > 0) player->SetBumpFlag(fa2040::CleoCopter::BUMP_RIGHT);
							if (mtv.SurfaceNormal.x < 0) player->SetBumpFlag(fa2040::CleoCopter::BUMP_LEFT);
							if (mtv.SurfaceNormal.y > 0) player->SetBumpFlag(fa2040::CleoCopter::BUMP_UP);
							if (mtv.SurfaceNormal.y < 0) player->SetBumpFlag(fa2040::CleoCopter::BUMP_DOWN);
						}
					}

					return 1;
				}
				
				return 0;
			}

			// ----------------------------------------------------------------
			// find node(s) the ray intercepts when cleopcopter frires
			
			bool FindNodesInterceptedByRay(const glm::vec3 &a, const glm::vec3 &b, glm::vec3 &impactpoint, glm::vec3 &impactnormal, vml::views::View *view)
			{
				// this never happens

				//float dx = b.x - a.x;
				//float dy = b.y - a.y;
				//float dz = b.z - a.z;
				//float d = dx * dx + dy * dy + dz * dz;
				//if (d > -vml::math::EPSILON && d < vml::math::EPSILON)
				//	return false;

				// camera hit detection

				float t1, t2;

				if (vml::geo3d::intersections::SphereVsRay(CamModel->GetBoundingBoxCenter(), CamModel->GetRadius()*0.8f, a, b, t1, t2) == vml::geo3d::intersections::DO_INTERSECTS)
				{
			//		vml::DebugRender.DrawSphere(CamModel->GetBoundingBoxCenter(), CamModel->GetRadius() * 2, vml::colors::Red, view);

					impactnormal = b - a;
					impactpoint = a + t1 * impactnormal;
					return true;
				}

			//	vml::DebugRender.DrawLine(a, b, vml::colors::Green, vml::colors::Green, view, false);

				float tmin;
				float tmax = FLT_MAX;
				glm::vec3 q = glm::vec3(FLT_MAX, FLT_MAX, FLT_MAX);
				vml::octree::OctreeCollisionSurface *collisiontriangle = nullptr;
				glm::vec3 p;

				for (size_t i = 0; i < SurfacesCount; ++i)
				{
					vml::octree::OctreeCollisionSurface *s = &CollisionSurfaces[i];

					if (!s->Visited)
					{
						s->Visited = 1;

						if (vml::geo3d::intersections::LineTriangleIntr(s->P0, s->P1, s->P2, a, b, p, tmin))
						{

					//		vml::DebugRender.DrawTriangle(collisiontriangle->P0, collisiontriangle->P1, collisiontriangle->P2, vml::colors::Grey, view);
					//		vml::DebugRender.DrawPoint(p, vml::colors::Green, view);

							if (tmin < tmax)
							{
								tmax = tmin;
								q = p;
								collisiontriangle = s;
							}
						}


					}
				}

				for (size_t i = 0; i < SurfacesCount; ++i)
					CollisionSurfaces[i].Visited = 0;

			//	if (collisiontriangle)
			//	{
			//		vml::DebugRender.DrawTriangle(collisiontriangle->P0, collisiontriangle->P1, collisiontriangle->P2, vml::colors::Grey, view);
			//		vml::DebugRender.DrawPoint(q, vml::colors::Green, view);
			//	}

				if (collisiontriangle)
				{
					impactpoint = q;
					impactnormal = collisiontriangle->N;
					return true;
				}

				return false;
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

			// ----------------------------------------------------------

			void RotatePlaceHoders()
			{
			
				glm::vec3 fwd = PadModel->GetForwardVector();
				glm::vec3 right = PadModel->GetRightVector();
				glm::vec3 up = PadModel->GetUpVector();
				glm::vec3 p0 = PadModel->GetTransformedPosition();

				float rad, dp,angle;
				float sx, cx;
				glm::vec3 p1, p2, p3;
				glm::vec3 u;
		
				// first place

				rad = (180 + PlaceHolderAngle)* vml::math::DEGTORAD;
				sx = sin(rad) * PlaceHolderDistance;
				cx = cos(rad) * PlaceHolderDistance;
				p2 = p0 + up * 2.0f + fwd * sx + right * cx;

				u = glm::normalize(RefuellerRobot.GetRootModel()->GetTransformedPosition() - p0);

				dp = acos(u.x);

				if (u.z > 0)
					angle = -dp - vml::math::PIDIV2;
				else
					angle = dp - vml::math::PIDIV2;

				RefuellerRobot.SetInitialPosition(p2);
				RefuellerRobot.SetInitialRootAngle(angle);

				// third place

				rad = (60 + PlaceHolderAngle)* vml::math::DEGTORAD;
				sx = sin(rad) * PlaceHolderDistance;
				cx = cos(rad) * PlaceHolderDistance;
				p3 = p0 + up * 2.0f + fwd * sx + right * cx;

				u = glm::normalize(RefurbishRobot.GetRootModel()->GetTransformedPosition() - p0);

				dp = acos(u.x);

				if (u.z > 0)
					angle = -dp - vml::math::PIDIV2;
				else
					angle = dp - vml::math::PIDIV2;

				RefurbishRobot.SetInitialPosition(p3);
				RefurbishRobot.SetInitialRootAngle(angle);

				// forth place

				rad = (300 + PlaceHolderAngle)* vml::math::DEGTORAD;
				sx = sin(rad) * PlaceHolderDistance;
				cx = cos(rad) * PlaceHolderDistance;
				p1 = p0 + up * 2.0f + fwd * sx + right * cx;

				u = glm::normalize(WelderRobot0.RootModel->GetTransformedPosition() - p0);

				dp = acos(u.x);

				if (u.z > 0)
					angle = -dp - vml::math::PIDIV2;
				else
					angle = dp - vml::math::PIDIV2;

				WelderRobot0.SetInitialPosition(p1);
				WelderRobot0.SetInitialRootAngle(angle);

			}

			// ----------------------------------------------------------

			void InitPlaceHoders()
			{

				glm::vec3 fwd   = PadModel->GetForwardVector();
				glm::vec3 right = PadModel->GetRightVector();
				glm::vec3 up    = PadModel->GetUpVector();
				glm::vec3 p0    = PadModel->GetTransformedPosition();

				float rad,sx, cx;
				
				// first place

				rad = 180 * vml::math::DEGTORAD;
				sx = sin(rad) * PlaceHolderDistance;
				cx = cos(rad) * PlaceHolderDistance;
				RefuellerRobot.SetInitialPosition(p0 + up * 2.0f + fwd * sx + right * cx);
				RefuellerRobot.SetInitialRootAngle(0 * vml::math::DEGTORAD);

				// second place

				rad = 300*vml::math::DEGTORAD;
				sx = sin(rad) * PlaceHolderDistance;
				cx = cos(rad) * PlaceHolderDistance;
				WelderRobot0.SetInitialPosition(p0 + up * 2.0f + fwd * sx + right * cx);
				WelderRobot0.SetInitialRootAngle(240 * vml::math::DEGTORAD);

				// third place

				rad = 60 * vml::math::DEGTORAD;
				sx = sin(rad) * PlaceHolderDistance;
				cx = cos(rad) * PlaceHolderDistance;
				RefurbishRobot.SetInitialPosition(p0 + up * 2.0f + fwd * sx + right * cx);
				RefurbishRobot.SetInitialRootAngle(120 * vml::math::DEGTORAD);
							
			}

			// -------------------------------------------------------------------

			void Controller(vml::views::View *view, fa2040::CleoCopter *player)
			{

				bool rotateplaceholders = 0;

				// init robot position

				if (RobotState == 0)
				{
					RobotState = 1;
					InitPlaceHoders();
				}
				
				// if not copter , exit , this is used during debug

				if (!player) return;
				
				// check if copter has shut motors down

				if (player->HasShutDown())
				{

					if (!player->ScientistStack.IsEmpty())
					{
						player->Deploying = 1;

						if (State == 0)
						{
							if (player->ScientistStack.Size()!=0)
								vml::os::Trace("Droppin %d scientist\n", player->ScientistStack.Size());

							ClockStart = std::clock();
							ScientistDroppedIndex=0;
							State = 1;

						}
					
						if (State == 1)
						{
							float delta = 0.5f;

							float thicks = (std::clock() - ClockStart) / (double)CLOCKS_PER_SEC;

							if (thicks > delta)
							{
								ClockStart = std::clock();
								
								if (ScientistDroppedIndex < player->ScientistStack.Size())
								{
									vml::os::Trace("Dropped scientist %d\n", ScientistDroppedIndex);
									player->ScientistStack[ScientistDroppedIndex++]->Boarded = fa2040::Scientist::GETTINGDOWN;
								}

							}
				
							// deploying scientist login and animation

							float da = 0.125f;

							glm::vec3 v = HoleModel->GetForwardVector();

							for (size_t i = 0; i < player->ScientistStack.Size(); ++i)
							{

								fa2040::Scientist *sci = player->ScientistStack[i];
								
								sci->RootModel->SetInvisibleToFalse();	// set scientist visible again  see landingpad file

								if (sci->Boarded == fa2040::Scientist::GETTINGDOWN)
								{
									const glm::vec3& copterpos = player->Get3DObject()->GetRootModel()->GetPosition();

									// 4.5 is the drop height from the copter

									if (copterpos.y - sci->RootModel->GetPosition().y - 4.5 < 0)
									{
										sci->RootModel->SetPositionY(sci->RootModel->GetPosition().y - 0.0025f);
									}
									else
									{
										sci->Boarded = fa2040::Scientist::ONBAY;
									}

									float angle = sci->Angle;
									glm::vec3 u = sci->RootModel->GetForwardVector();
									float dw = -u.x*v.z + u.z*v.x;

									// check if vector are antiparallel

									if (dw < 0) angle += da;
									else
										angle -= da;

									sci->RootModel->SetAngles(0, angle, 0);
									sci->Angle = angle;
									sci->Dir = u;

									sci->Animations[sci->RUNNING].Play2(0);

									//	vml::os::Trace("%f\n",dw);

							//		vml::DebugRender.DrawSphere(sci->Object, vml::colors::Yellow, view);
							//		vml::DebugRender.DrawArrow(sci->RootModel->GetPosition(), sci->RootModel->GetPosition() + u * 100.0f, vml::colors::Green, view);

								}

								if (sci->Boarded == fa2040::Scientist::ONBAY)
								{
									vml::DebugRender.DrawSphere(view,sci->Object, vml::colors::Green);

									sci->Animations[sci->RUNNING].Play2(0);
									sci->Pos = sci->RootModel->GetPosition();
									sci->Dir.y = 0;
									sci->Pos += sci->Dir*sci->Speed;
									sci->RootModel->SetPosition(sci->Pos);

									glm::vec3 d = HoleModel->GetTransformedPosition() - sci->Pos;

									if (sci->Dir.x*d.x + sci->Dir.y*d.y + sci->Dir.z*d.z < 10)
									{
										sci->Boarded = fa2040::Scientist::SAVED;
									}

								//	vml::os::Trace("%d\n", player->ScientistStack.Size());
								}
							}

							// check if all scientsti are saved

							int allsaved = 0;
							for (size_t i = 0; i < player->ScientistStack.Size(); ++i)
								if ( player->ScientistStack[i]->Boarded == fa2040::Scientist::SAVED ) allsaved++;
							if (allsaved == player->ScientistStack.Size())
								State = 2;
						}

						if (State == 2)
						{
							player->ScientistStack.Clean();
							State = 0;
							player->Deploying = 0;
							vml::os::Trace("All saved\n");
						}
					}
				}
				
				// if copter has landed and motors are off
				// do repair routine

				if (player->HasShutDown())
				{
					if (player->ScientistStack.IsEmpty())
					{
						
						//

						if ( !IsLowPoyTransformed)
						{
							LowPolyModel.Transform( player->GetRootModel()->GetMptr(),
													player->GetRootModel()->GetRightVector(),
													player->GetRootModel()->GetUpVector(),
													player->GetRootModel()->GetForwardVector());

							IsLowPoyTransformed = 1;
						}

						//

						if (RobotState == 1)
						{
							if (!player->isRefuelled())
							{
								if (RefuellerRobot.GetState() == 0)
									RefuellerRobot.Start();

								RefuellerRobot.Controller(view, &LowPolyModel, PlaceHolderAngle, PlaceHolderSpeed, rotateplaceholders);

								if (RefuellerRobot.HasEnded())
								{
									RobotState = 2;
								}

								if (rotateplaceholders)
								{
									RotatePlaceHoders();
								}
							}

						}

						if (RobotState == 2)
						{
							if (!player->IsReplenished())
							{
								if (RefurbishRobot.GetState() == 0)
									RefurbishRobot.Start();

								RefurbishRobot.Controller(view, &LowPolyModel, PlaceHolderAngle, PlaceHolderSpeed, rotateplaceholders);

								if (RefurbishRobot.HasEnded())
								{
									RobotState = 3;
								}

								if (rotateplaceholders)
								{
									RotatePlaceHoders();
								}
							}
						}

						if (RobotState == 3)
						{

							// first welder

							if (WelderRobot0.GetState() == 0)
								WelderRobot0.Start();

							WelderRobot0.Controller(view, &LowPolyModel, PlaceHolderAngle, PlaceHolderSpeed, rotateplaceholders);

							if (WelderRobot0.GetState() == 4)
							{

								// add spotlight to copeter

								int lcount = vml::DebugRender.PbrLights;
								vml::DebugRender.PbrLightPositions[lcount].x = WelderRobot0.GetLastRepairedPoint().x;
								vml::DebugRender.PbrLightPositions[lcount].y = WelderRobot0.GetLastRepairedPoint().y;
								vml::DebugRender.PbrLightPositions[lcount].z = WelderRobot0.GetLastRepairedPoint().z;
								vml::DebugRender.PbrLightType[lcount] = 1;
								vml::DebugRender.PbrLightPower[lcount] = 10000.0f;
								vml::DebugRender.PbrLightColors[lcount] = glm::vec3(1, 1, 0.01);
								vml::DebugRender.PbrLights++;

						//		player->SparkRepair(WelderRobot0.GetLastRepairedPoint(), glm::vec3(0, 1, 0));
							}

							if (rotateplaceholders )
							{
								PlaceHolderAngle += PlaceHolderSpeed;
								RotatePlaceHoders();
							}

							if (WelderRobot0.HasEnded())
							{
								RobotState = 4;
							}

						}

						if (RobotState == 4)
						{
							if (PlaceHolderAngle > 0)
								PlaceHolderAngle -= PlaceHolderSpeed;
							if (PlaceHolderAngle < 0)
								PlaceHolderAngle += PlaceHolderSpeed;

							RotatePlaceHoders();
							LowPolyModel.ResetRepaired();
						}
						
					}
				}
				else
				{
					RefuellerRobot.Idle();
					RefurbishRobot.Idle();
					WelderRobot0.Idle();
					RobotState = 1;
					IsLowPoyTransformed = 0;
				}
				
//				vml::os::Trace("RobotState : %d , PlayerShutDown : %d , it : %d\n", RobotState,player->HasShutDown(), Cnt++);
				
				if (player->HasShutDown() )
				{
					//	vml::os::Trace("ShutDown , RobotState :  %d , it : %d\n",RobotState,Cnt++);
					
					if(RobotState!=4)
					{ 
					//	vml::os::Trace("Deploying\n");
						player->Deploying = 1;
					}
					else
					{
					//	vml::os::Trace("NOT Deploying\n");
						player->Deploying = 0;
					}
				}
				
			}

			// ---------------------------------------------------
			// ctor / dtor

			RepairHub()
			{
				Object           = nullptr;
				RootModel        = nullptr;
				HoleModel        = nullptr;
				BridgeModel      = nullptr;
				PadModel         = nullptr;
				RailsModel       = nullptr;
				Rosone0Model     = nullptr;
				Rosone1Model     = nullptr;
				Rosone2Model     = nullptr;
				PilonModel       = nullptr;
				CamHolderModel   = nullptr;
				CamModel         = nullptr;
				BrokenWallModel  = nullptr;
				MTVSArray		 = nullptr;
				MTVSCount		 = 0;
				MTVSs			 = 0;
				PointsCount		 = 0;
				SurfacesCount	 = 0;

				// hit anim

				HitAnimState	  = false;
				HitAnimIterations = 100;
				HitAnimCounter    = 0;
				HitSpeedLimit	  = 100;
				IsLowPoyTransformed = false;

				PlaceHolderDistance = 45.0f;
				PlaceHolderAngle	= 0;
				PlaceHolderSpeed	= 0.1f;
				RobotState			= 0;
			
				LaserFlash			= nullptr;
				LaserAnimState	    = 0;
				AnimFactor			= 0.0f;
				LaserOpeningSpeed	= 0.02f;
				LaserClosingSpeed	= 0.02f;
				LaserRotationSpeed  = 0.025f;

				State					= 0;
				ScientistDroppedIndex	= 0;

			}

			~RepairHub()
			{
				if (MTVSArray) { delete MTVSArray; MTVSArray = nullptr; }
			}

	};

}
