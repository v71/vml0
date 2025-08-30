#pragma once


namespace fa2040
{
	class Wall
	{

		private:

			// block states

			static const unsigned int BLOCKNODAMAGE	   = 0;	// no damage
			static const unsigned int BLOCKDAMAGE1	   = 1;	// damage lv1
			static const unsigned int BLOCKDAMAGE2     = 2;	// damage lv2
			static const unsigned int BLOCKOBLITERATED = 3;	// total damage

			// private data

			vml::models::Model3d  *RootModel;
			vml::models::Model3d  *LowerBaseModel;
			vml::models::Model3d  *UpperBaseModel;
			vml::models::Model3d **Blocks;
			int					  *BlockDamageState;
			int					  *BlockDamageCount;
			int					   BlockDamageLimit;
			int					   W, H;
			int					   BlocksCount;
			bool				   BlockHit;
			glm::vec3			   AABBoxCollider[8];
			float				   WallDx;
			float				   WallSpeed;
			float				   BlockWidth;

			// colliders

			vml::geo3d::collisions::EllipsoidCollider *UpperCollider;
			vml::geo3d::collisions::EllipsoidCollider *LowerCollider;
			vml::geo3d::collisions::ApproximatedEllipsoid ApproxCollider;

			// linear control

			bool									   HitAnimState;
			int										   HitAnimCounter;
			int										   HitAnimIterations;
			bool									   BrokenWall;

		public:

			// mesh models

			static const unsigned int NODAMAGE = 0;	// no damage
			static const unsigned int L1DAMAGE = 1;	// first crack
			static const unsigned int L2DAMAGE = 2;	// second crack
			static const unsigned int UPPER_LEFT_DAMAGE = 3;	// top left damaged block
			static const unsigned int TOP_DAMAGE = 4;	// top damaged block
			static const unsigned int UPPER_RIGHT_DAMAGE = 5;	// top right damaged block
			static const unsigned int RIGHT_DAMAGE = 6;	// right damaged block
			static const unsigned int BOTTOM_RIGHT_DAMAGE = 7;	// right bottom damaged block
			static const unsigned int BOTTOM_DAMAGE = 8;	// bottom damaged block
			static const unsigned int BOTTOM_LEFT_DAMAGE = 9;	// left bottom damaged block
			static const unsigned int LEFT_DAMAGE = 10;	// left damaged block

			// --------------------------------------------------------------

			vml::objects::Object3d	  *Object;
			int						   WallState;
			std::clock_t			   WallClock;
			float					   SpawnTimeInterval;

			// -------------------------------------------------------------------
			// Object creation

			void CreateObject(const std::string &gameprojectdir, const std::string &name,const int bw,const int bh)
			{

				Object = new vml::objects::Object3d(name);

				int rendermode = vml::models::Model3d::RENDER_SOLID;
				int lighttype = vml::shaders::GlShaderProgram::PBR_POINT_LIGHT;

				rendermode = vml::models::Model3d::RENDER_WIRE;

				RootModel = Object->AddModel("base",
											 "builtin\\cube.3df",
											 glm::vec3(0, 0, 0),
											 glm::vec3(0, 0, 0),
											 glm::vec3(1, 1, 1),
											 rendermode,
											 lighttype);

				W = bw;
				H = bh;

				BlocksCount = W * H;

				rendermode = vml::models::Model3d::RENDER_SOLID;

				Blocks = new vml::models::Model3d *[BlocksCount];
				BlockDamageState = new int[BlocksCount];
				BlockDamageCount = new int[BlocksCount];

				for (size_t i = 0; i < BlocksCount; ++i)
				{
					Blocks[i] = Object->AddModel("block" + vml::strings::StringConverter::FromIntToString(i),
												 "fa2040\\blocks2\\newblock3.3df",
												 glm::vec3(0, 0, 0),
												 glm::vec3(0, 0, 0),
												 glm::vec3(1, 1, 1),
												 rendermode,
												 lighttype);

					Blocks[i]->AddMultipleMesh("fa2040\\blocks2\\damaged1.3df");
					Blocks[i]->AddMultipleMesh("fa2040\\blocks2\\damaged2.3df");
					Blocks[i]->AddMultipleMesh("fa2040\\blocks2\\damagedupperleft.3df");
					Blocks[i]->AddMultipleMesh("fa2040\\blocks2\\damagedtop2.3df");
					Blocks[i]->AddMultipleMesh("fa2040\\blocks2\\damagedupperright.3df");
					Blocks[i]->AddMultipleMesh("fa2040\\blocks2\\damagedright2.3df");
					Blocks[i]->AddMultipleMesh("fa2040\\blocks2\\damagedlowerright.3df");
					Blocks[i]->AddMultipleMesh("fa2040\\blocks2\\damagedlower2.3df");
					Blocks[i]->AddMultipleMesh("fa2040\\blocks2\\damagedlowerleft.3df");
					Blocks[i]->AddMultipleMesh("fa2040\\blocks2\\left.3df");

				}

				// add bottom base

				float h = Blocks[0]->GetBoundingBoxExtents().y;

				LowerBaseModel = Object->AddModel("lowerbase",
												  "fa2040\\blocks2\\newbigrail3.3df",
												  glm::vec3(0, -H/2*h-h+0.4, 0),
												  glm::vec3(0, -90, 0),
												  glm::vec3(1, 1, 1),
												  rendermode,
												  lighttype);

				UpperBaseModel = Object->AddModel("upperbase",
												  "fa2040\\blocks2\\newbigrail3.3df",
												  glm::vec3(0, H / 2 * h + h-0.4, 0),
												  glm::vec3(0, -90, -180),
												  glm::vec3(1, 1, 1),
												  rendermode,
												  lighttype);

				// finalize object

				float Size = 12*2;

				for (size_t i = 0; i < BlocksCount; ++i)
					Object->Link("base", "block" + vml::strings::StringConverter::FromIntToString(i));

				// add lower base

				Object->Link("Base", "lowerbase");
				Object->Link("Base", "upperbase");

				Object->Finalize(glm::vec3(0, 0, 0), glm::vec3(0, 90, 0), glm::vec3(Size, Size, Size));

				// add it to manager

				vml::ObjectManager->Add(Object);

				for (size_t i = 0; i < BlocksCount; ++i)
					Blocks[i]->UnlockPosition();

				float dx = Blocks[0]->GetBoundingBoxExtents().x;
				float dy = Blocks[0]->GetBoundingBoxExtents().y;
				float dz = Blocks[0]->GetBoundingBoxExtents().z;

				dx = Blocks[0]->GetCurrentMesh()->GetBoundingBoxExtents().x*Size;
				dy = Blocks[0]->GetCurrentMesh()->GetBoundingBoxExtents().y*Size;
				dz = Blocks[0]->GetCurrentMesh()->GetBoundingBoxExtents().z*Size;

				BlockWidth=dz;

				float xoffset = -dx * W *0.5f + dx * 0.5f;
				float yoffset = -dy * H *0.5f + dy * 0.5f;

				int k = 0;

				// wall is initially closed

				WallDx = -BlockWidth * (float(W) + 1);

				glm::vec3 dir = RootModel->GetForwardVector()*WallDx;

				for (size_t j = 0; j < H; ++j)
				{
					for (size_t i = 0; i < W; ++i)
					{
						Blocks[k++]->SetPosition(dx*i + xoffset+dir.x, dy*j + yoffset+dir.y, dir.z);
					}
				}

				glm::vec3 scale= glm::vec3(dx*W / Size, dy*H / Size, dz / Size);
				RootModel->Scale(scale);
				RootModel->SetInvisibleToTrue();

				Object->DropToFloor();

				//  add colliders

				UpperCollider = Object->AddEllipsoidCollider(UpperBaseModel, glm::vec3(0, 0, 0), glm::vec3(25*4, 25*2, 150*3));
				LowerCollider = Object->AddEllipsoidCollider(LowerBaseModel, glm::vec3(0, 0, 0), glm::vec3(25*4, 25*2, 150*3));

				for (size_t i = 0; i < BlocksCount; ++i) Blocks[i]->SetInvisibleToFalse();
				for (size_t i = 0; i < BlocksCount; ++i) Blocks[i]->SetMesh(NODAMAGE);
				for (size_t i = 0; i < BlocksCount; ++i) BlockDamageState[i] = BLOCKNODAMAGE;
				for (size_t i = 0; i < BlocksCount; ++i) BlockDamageCount[i] = 0;
			
				WallState = 0;

				WallClock = std::clock();
			}

			// --------------------------------------------------------------

			vml::models::Model3d *GetBrick(int i, int j)
			{
				return Blocks[i + j * W];
			}

			vml::models::Model3d *GetBrick(int i)
			{
				return Blocks[i];
			}

			// --------------------------------------------------------------

			vml::objects::Object3d	*Get3DObject()	const { return Object; }
			vml::models::Model3d	*GetRootModel() const {	return RootModel;}
			vml::models::Model3d *GetLowerBaseModel() const { return LowerBaseModel; }
			vml::models::Model3d *GetUpperBaseModel() const { return UpperBaseModel; }
			vml::geo3d::collisions::EllipsoidCollider *GetUpperCollider() const { return UpperCollider; }
			vml::geo3d::collisions::EllipsoidCollider *GetLowerCollider() const { return LowerCollider; }
			const glm::vec3 *GetAlignedBoundingBoxCollider() const { return AABBoxCollider; }
			int GetWidth() const { return W; }
			int GetHeight() const { return H; }
			bool IsBroken() const { return BrokenWall; }
			float GetBlockWidth() const { return BlockWidth; }

			// -----------------------------------------------------------

			void Pierce(const int blocki, const int blockj)
			{

			//	vml::os::Trace("Piercing %d %d\n",blocki,blockj);

				int index = blocki + blockj * W;

				if (BlockDamageState[index] == BLOCKNODAMAGE)
				{
					if (BlockDamageCount[index] == BlockDamageLimit)
					{
						Blocks[index]->SetMesh(L1DAMAGE);
						BlockDamageState[index] = BLOCKDAMAGE1;
						BlockDamageCount[index] = 0;
					}
					else
					{
						BlockDamageCount[index]++;
					}
				}

				if (BlockDamageState[index] == BLOCKDAMAGE1)
				{
					if (BlockDamageCount[index] == BlockDamageLimit)
					{
						Blocks[index]->SetMesh(L2DAMAGE);
						BlockDamageState[index] = BLOCKDAMAGE2;
						BlockDamageCount[index] = 0;
					}
					else
					{
						BlockDamageCount[index]++;
					}
				}

				if (BlockDamageState[index] == BLOCKDAMAGE2)
				{
					if (BlockDamageCount[index] == BlockDamageLimit)
					{
						Blocks[index]->SetMesh(L2DAMAGE);
						BlockDamageState[index] = BLOCKOBLITERATED;
						BlockDamageCount[index] = 0;
						Blocks[index]->SetInvisibleToTrue();
						BrokenWall = 1;
					
					}
					else
					{
						BlockDamageCount[index]++;
					}
				}

				
				// obliterate half damaged blocks

				if (Blocks[index]->GetCurrentMeshFrame() != NODAMAGE)
				{
					if (Blocks[index]->GetCurrentMeshFrame() != L1DAMAGE)
					{
						if (Blocks[index]->GetCurrentMeshFrame() != L2DAMAGE)
						{
							BlockDamageState[index] = BLOCKOBLITERATED;
							BlockDamageCount[index] = 0;
							Blocks[index]->SetInvisibleToTrue();
							return;
						}
					}
				}
				
				if (BlockDamageState[index] == BLOCKNODAMAGE)
				{
					if (BlockDamageCount[index] == BlockDamageLimit)
					{
						Blocks[index]->SetMesh(L1DAMAGE);
						BlockDamageState[index] = BLOCKDAMAGE1;
						BlockDamageCount[index] = 0;
					}
					else
					{
						BlockDamageCount[index]++;
					}
				}
				
				if (BlockDamageState[index] == BLOCKDAMAGE1)
				{
					if (BlockDamageCount[index] == BlockDamageLimit)
					{
						Blocks[index]->SetMesh(L2DAMAGE);
						BlockDamageState[index] = BLOCKDAMAGE2;
						BlockDamageCount[index] = 0;
					}
					else
					{
						BlockDamageCount[index]++;
					}
				}
			
				if (BlockDamageState[index] == BLOCKDAMAGE2)
				{
					if (BlockDamageCount[index] == BlockDamageLimit)
					{
						Blocks[index]->SetMesh(L2DAMAGE);
						BlockDamageState[index] = BLOCKOBLITERATED;
						BlockDamageCount[index] = 0;
						Blocks[index]->SetInvisibleToTrue();
						BrokenWall = 1;
					}
					else
					{
						BlockDamageCount[index]++;
					}
				}

				if (BlockDamageState[index] != BLOCKOBLITERATED)
					return;

//				vml::os::Trace("%d %d\n", BlockDamageState[index], BlockDamageCount[index]);

				int lu[2];

				// top left damaged block

				lu[0] = blocki - 1;
				lu[1] = blockj + 1;

				if (lu[0] >= 0 && lu[1] < H)
				{

					index = lu[0] + lu[1] * W;

					if (!Blocks[index]->IsInvisible())
					{
						if (Blocks[index]->GetCurrentMeshFrame() == NODAMAGE)
						{
							Blocks[index]->SetMesh(UPPER_LEFT_DAMAGE);
							Blocks[index]->SetInvisibleToFalse();
						}
					}
				}

				// top right damaged block

				lu[0] = blocki + 1;
				lu[1] = blockj + 1;

				if (lu[0] < W && lu[1] < H)
				{

					index = lu[0] + lu[1] * W;

					if (!Blocks[index]->IsInvisible())
					{
						if (Blocks[index]->GetCurrentMeshFrame() == NODAMAGE)
						{
							Blocks[index]->SetMesh(UPPER_RIGHT_DAMAGE);
							Blocks[index]->SetInvisibleToFalse();
						}
					}
				}

				// bottom right damage

				lu[0] = blocki + 1;
				lu[1] = blockj - 1;

				if (lu[0] < W && lu[1] >= 0)
				{
					index = lu[0] + lu[1] * W;

					if (!Blocks[index]->IsInvisible())
					{
						if (Blocks[index]->GetCurrentMeshFrame() == NODAMAGE)
						{
							Blocks[index]->SetMesh(BOTTOM_RIGHT_DAMAGE);
							Blocks[index]->SetInvisibleToFalse();
						}
					}
				}

				// bottom left damage

				lu[0] = blocki - 1;
				lu[1] = blockj - 1;

				if (lu[0] >= 0 && lu[1] >= 0)
				{

					index = lu[0] + lu[1] * W;

					if (!Blocks[index]->IsInvisible())
					{
						if (Blocks[index]->GetCurrentMeshFrame() == NODAMAGE)
						{
							Blocks[index]->SetMesh(BOTTOM_LEFT_DAMAGE);
							Blocks[index]->SetInvisibleToFalse();
						}
					}
				}

				// top damaged block 

				lu[0] = blocki;
				lu[1] = blockj + 1;

				if (lu[1] < H)
				{

					index = lu[0] + lu[1] * W;

					if (!Blocks[index]->IsInvisible())
					{
						if (Blocks[index]->GetCurrentMeshFrame() == NODAMAGE)
						{
							Blocks[index]->SetMesh(TOP_DAMAGE);
							Blocks[index]->SetInvisibleToFalse();
						}
					}
				}

				// bottom damage

				lu[0] = blocki;
				lu[1] = blockj - 1;

				if (lu[1] >= 0)
				{
					//	vml::os::Trace("lu : %d %d %d %d\n", i, j, lu[0], lu[1]);

					index = lu[0] + lu[1] * W;

					if (!Blocks[index]->IsInvisible())
					{
						if (Blocks[index]->GetCurrentMeshFrame() == NODAMAGE)
						{
							Blocks[index]->SetMesh(BOTTOM_DAMAGE);
							Blocks[index]->SetInvisibleToFalse();
						}
					}
				}

				// rightht damaged block

				lu[0] = blocki + 1;
				lu[1] = blockj;

				if (lu[0] < W)
				{
					//	vml::os::Trace("lu : %d %d , %d %d\n", lu[0], lu[1], lu[0] >= 0, lu[1] < H);

					index = lu[0] + lu[1] * W;

					if (!Blocks[index]->IsInvisible())
					{
						if (Blocks[index]->GetCurrentMeshFrame() == NODAMAGE)
						{
							Blocks[index]->SetMesh(RIGHT_DAMAGE);
							Blocks[index]->SetInvisibleToFalse();
						}

						if (Blocks[index]->GetCurrentMeshFrame() == UPPER_RIGHT_DAMAGE)
						{
							Blocks[index]->SetMesh(RIGHT_DAMAGE);
							Blocks[index]->SetInvisibleToFalse();
						}

						if (Blocks[index]->GetCurrentMeshFrame() == BOTTOM_RIGHT_DAMAGE)
						{
							Blocks[index]->SetMesh(RIGHT_DAMAGE);
							Blocks[index]->SetInvisibleToFalse();
						}

					}
				}

				// left damage

				lu[0] = blocki - 1;
				lu[1] = blockj;

				if (lu[0] >= 0)
				{
					//	vml::os::Trace("lu : %d %d %d %d\n", i, j, lu[0], lu[1]);

					index = lu[0] + lu[1] * W;

					if (!Blocks[index]->IsInvisible())
					{
						if (Blocks[index]->GetCurrentMeshFrame() == NODAMAGE)
						{
							Blocks[index]->SetMesh(LEFT_DAMAGE);
							Blocks[index]->SetInvisibleToFalse();
						}

						if (Blocks[index]->GetCurrentMeshFrame() == UPPER_LEFT_DAMAGE)
						{
							Blocks[index]->SetMesh(LEFT_DAMAGE);
							Blocks[index]->SetInvisibleToFalse();
						}

						if (Blocks[index]->GetCurrentMeshFrame() == BOTTOM_LEFT_DAMAGE)
						{
							Blocks[index]->SetMesh(LEFT_DAMAGE);
							Blocks[index]->SetInvisibleToFalse();
						}

					}
				}
				
			}

			// --------------------------------------------------------------

			void ProcessWallShardCollisions(vml::views::View *view, const glm::vec3 &a, const glm::vec3 &b,const glm::vec3 &impactpoint)
			{

				int BlockI = -1;
				int BlockJ = -1;

				BlockHit = false;

				//for (size_t i = 0; i < BlocksCount; ++i) Blocks[i]->SetAABoundingBoxToFalse();

				vml::models::Model3d *nearestblock = nullptr;

				float distmin = FLT_MAX;

				for (size_t j = 0; j < H; ++j)
				{
					for (size_t i = 0; i < W; ++i)
					{
						
						int index = i + j * W;

						if (vml::geo3d::intersections::SphereVsRay(Blocks[index]->GetTransformedPosition(), Blocks[index]->GetRadius(), a, b) == vml::geo3d::intersections::DO_INTERSECTS)
						{
						//	vml::DebugRender.DrawSphere(Blocks[index], vml::colors::Red, view);

							float dx = b.x - impactpoint.x;
							float dy = b.y - impactpoint.y;
							float dz = b.z - impactpoint.z;
							float dist = dx * dx + dy * dy + dx * dz;
						
							
							if (dist < distmin)
							{
								nearestblock = Blocks[index];
								distmin = dist;
								BlockI = i;
								BlockJ = j;
								BlockHit = true;
							}
							
						}
						
					}
				}

				if (BlockHit)
				{
				//	Blocks[BlockI + BlockJ * W]->SetAABoundingBoxToTrue();
					Pierce(BlockI,BlockJ);
				}

			}

			// --------------------------------------------------------------

			void Controller(vml::views::View *view, float deltatime)
			{

				float denum = -BlockWidth * (float(W) + 1);

				if (WallState == 1)
				{
					MoveWall(deltatime*WallSpeed);
					if (WallDx / denum < -1)
						WallState = 2;
				}

				if (WallState == 3)
				{
					MoveWall(-deltatime * WallSpeed);
					if (WallDx / denum > 1)
						WallState = 0;
				}


				/*
				AABBoxCollider[0] = RootModel->GetOrientedBoundingBox()[0];
				AABBoxCollider[1] = RootModel->GetOrientedBoundingBox()[1];
				AABBoxCollider[2] = RootModel->GetOrientedBoundingBox()[2];
				AABBoxCollider[3] = RootModel->GetOrientedBoundingBox()[3];
				AABBoxCollider[4] = RootModel->GetOrientedBoundingBox()[4];
				AABBoxCollider[5] = RootModel->GetOrientedBoundingBox()[5];
				AABBoxCollider[6] = RootModel->GetOrientedBoundingBox()[6];
				AABBoxCollider[7] = RootModel->GetOrientedBoundingBox()[7];

				glm::vec3 dirz = RootModel->GetRightVector()*WallDx;

				AABBoxCollider[0] += dirz;
				AABBoxCollider[1] += dirz;
				AABBoxCollider[2] += dirz;
				AABBoxCollider[3] += dirz;
				AABBoxCollider[4] += dirz;
				AABBoxCollider[5] += dirz;
				AABBoxCollider[6] += dirz;
				AABBoxCollider[7] += dirz;
				
				vml::DebugRender.DrawLine(AABBoxCollider[0], AABBoxCollider[1], vml::colors::White, vml::colors::White, view);
				vml::DebugRender.DrawLine(AABBoxCollider[1], AABBoxCollider[2], vml::colors::White, vml::colors::White, view);
				vml::DebugRender.DrawLine(AABBoxCollider[2], AABBoxCollider[3], vml::colors::White, vml::colors::White, view);
				vml::DebugRender.DrawLine(AABBoxCollider[3], AABBoxCollider[0], vml::colors::White, vml::colors::White, view);
				vml::DebugRender.DrawLine(AABBoxCollider[4], AABBoxCollider[5], vml::colors::White, vml::colors::White, view);
				vml::DebugRender.DrawLine(AABBoxCollider[5], AABBoxCollider[6], vml::colors::White, vml::colors::White, view);
				vml::DebugRender.DrawLine(AABBoxCollider[6], AABBoxCollider[7], vml::colors::White, vml::colors::White, view);
				vml::DebugRender.DrawLine(AABBoxCollider[7], AABBoxCollider[4], vml::colors::White, vml::colors::White, view);
				*/
			}

			// --------------------------------------------------------------

			void ResetWall()
			{
				for (size_t i = 0; i < BlocksCount; ++i) Blocks[i]->SetInvisibleToFalse();
				for (size_t i = 0; i < BlocksCount; ++i) Blocks[i]->SetMesh(NODAMAGE);
				for (size_t i = 0; i < BlocksCount; ++i) BlockDamageState[i] = BLOCKNODAMAGE;
				for (size_t i = 0; i < BlocksCount; ++i) BlockDamageCount[i] = 0;

				// reset blocks position
			
				float Size = 24;
				
				size_t k = 0;

				float dx = Blocks[0]->GetCurrentMesh()->GetBoundingBoxExtents().x*Size;
				float dy = Blocks[0]->GetCurrentMesh()->GetBoundingBoxExtents().y*Size;
				float dz = Blocks[0]->GetCurrentMesh()->GetBoundingBoxExtents().z*Size;
			
				BlockWidth = dz;
				WallDx = -BlockWidth * (float(W) + 1);
				
				glm::vec3 dir = RootModel->GetForwardVector()*WallDx;

				float xoffset = -dx * W *0.5f + dx * 0.5f;
				float yoffset = -dy * H *0.5f + dy * 0.5f;

				for (size_t j = 0; j < H; ++j)
				{
					for (size_t i = 0; i < W; ++i)
					{
						Blocks[k++]->SetPosition(dx*i + xoffset + dir.x, dy*j + yoffset + dir.y, dir.z);
					}
				}
				
				WallState = 0;

			}

			// ----------------------------------------------------------

			void MoveWall(float dz)
			{
				
				glm::vec3 dir = RootModel->GetForwardVector()*dz;
				for (size_t i = 0; i < BlocksCount; ++i)
					Blocks[i]->Move(dir);
				WallDx += dz;
				
			}

			// ----------------------------------------------------------

			float GetWallDx()
			{
				return WallDx;
			}

			// ----------------------------------------------------------

			void ProcessCollision(vml::views::View *view, fa2040::CleoCopter *player)
			{
				
			//	vml::DebugRender.DrawArrow(RootModel->GetTransformedPosition(), RootModel->GetTransformedPosition() + RootModel->GetRightVector() * 100.0f, vml::colors::Red, view);

				float r1 = player->Get3DObject()->GetRadius()*0.5f;
				float r0 = Object->GetRadius();

				glm::vec3 d = Object->GetBoundingBoxCenter() - player->Get3DObject()->GetPosition();

				if (d.x*d.x + d.y*d.y + d.z*d.z > r0*r0 + r1 * r1 + 2 * r0*r1)
					return;
				
				glm::vec3 dirz = RootModel->GetRightVector()*WallDx;
				
				/*
				r0 = 100.0f;
				d = RootModel->GetBoundingBoxCenter() + dirz - player->Get3DObject()->GetPosition();

				if (WallState == 0)
				{
					if (d.x*d.x + d.y*d.y + d.z*d.z < r0*r0 + r1 * r1 + 2 * r0*r1)
					{
						WallState = 1;
					}
				}

				if (WallState == 2)
				{
					if (d.x*d.x + d.y*d.y + d.z*d.z < r0*r0 + r1 * r1 + 2 * r0*r1)
					{
						WallState = 0;
					}
				}
				
				if (WallState == 1)
					vml::DebugRender.DrawSphere(RootModel->GetBoundingBoxCenter() + dirz, r0 * 2, vml::colors::Red, view);
				*/

		//		vml::DebugRender.DrawColliderEllipsoid(LowerCollider, view);
		//		vml::DebugRender.DrawColliderEllipsoid(UpperCollider, view);
		//		vml::DebugRender.DrawAABBox(RootModel, vml::colors::Red, view);

				// collision between upper wall base
				
				r0 = UpperBaseModel->GetRadius();

				d = UpperBaseModel->GetTransformedPosition() - player->Get3DObject()->GetPosition();

				// squared distance comparison
				
				float l = d.x*d.x + d.y*d.y + d.z*d.z;

				if (l < r0 * r0 + r1 * r1 + 2 * r0 * r1)
				{
					
					vml::geo3d::collisions::MTV &mtv = player->Mtv;

					float d0 = sqrtf(l) - r0 - r1;

					if (d0 < -vml::math::EPSILON || d0 > vml::math::EPSILON)
					{
					//	vml::DebugRender.DrawColliderEllipsoid(UpperCollider, view);
						
						if (ApproxCollider.Transform(UpperCollider->GetPosition(),
												     UpperCollider->GetRightVector(),
												     UpperCollider->GetUpVector(),
												     UpperCollider->GetForwardVector(),
												     UpperCollider->GetRadii(),
												     player->GetFrontCollider()->GetPosition(),
												     player->GetFrontCollider()->GetRightVector(),
												     player->GetFrontCollider()->GetUpVector(),
												     player->GetFrontCollider()->GetForwardVector(),
												     player->GetFrontCollider()->GetRadii(),
												     mtv))
						{
						
							//	vml::DebugRender.DrawColliderApproxEllipsoid(&ApproxCollider, view);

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
				
							return;
						}
						
					}
					
				}
				
				// collision between lower base wall

				r0 = LowerBaseModel->GetRadius();

				d = LowerBaseModel->GetTransformedPosition() - player->Get3DObject()->GetPosition();

				// squared distance comparison

				l = d.x*d.x + d.y*d.y + d.z*d.z;

				if (l < r0 * r0 + r1 * r1 + 2 * r0 * r1)
				{
					
					vml::geo3d::collisions::MTV &mtv = player->Mtv;

					float d0 = sqrtf(l) - r0 - r1;

					if (d0 < -vml::math::EPSILON || d0 > vml::math::EPSILON)
					{
					//	vml::DebugRender.DrawColliderEllipsoid(LowerCollider, view);
						
						if (ApproxCollider.Transform(LowerCollider->GetPosition(),
													 LowerCollider->GetRightVector(),
													 LowerCollider->GetUpVector(),
													 LowerCollider->GetForwardVector(),
													 LowerCollider->GetRadii(),
													 player->GetFrontCollider()->GetPosition(),
													 player->GetFrontCollider()->GetRightVector(),
													 player->GetFrontCollider()->GetUpVector(),
													 player->GetFrontCollider()->GetForwardVector(),
													 player->GetFrontCollider()->GetRadii(),
													 mtv))
						{

							//	vml::DebugRender.DrawColliderApproxEllipsoid(&ApproxCollider, view);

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

							return;
						}
						
					}
					
				}

				// collision with movable wall
			
				AABBoxCollider[0] = RootModel->GetOrientedBoundingBox()[0];
				AABBoxCollider[1] = RootModel->GetOrientedBoundingBox()[1];
				AABBoxCollider[2] = RootModel->GetOrientedBoundingBox()[2];
				AABBoxCollider[3] = RootModel->GetOrientedBoundingBox()[3];
				AABBoxCollider[4] = RootModel->GetOrientedBoundingBox()[4];
				AABBoxCollider[5] = RootModel->GetOrientedBoundingBox()[5];
				AABBoxCollider[6] = RootModel->GetOrientedBoundingBox()[6];
				AABBoxCollider[7] = RootModel->GetOrientedBoundingBox()[7];

				AABBoxCollider[0] += dirz;
				AABBoxCollider[1] += dirz;
				AABBoxCollider[2] += dirz;
				AABBoxCollider[3] += dirz;
				AABBoxCollider[4] += dirz;
				AABBoxCollider[5] += dirz;
				AABBoxCollider[6] += dirz;
				AABBoxCollider[7] += dirz;
				/*
				vml::DebugRender.DrawLine(AABBoxCollider[0], AABBoxCollider[1], vml::colors::White, vml::colors::White, view);
				vml::DebugRender.DrawLine(AABBoxCollider[1], AABBoxCollider[2], vml::colors::White, vml::colors::White, view);
				vml::DebugRender.DrawLine(AABBoxCollider[2], AABBoxCollider[3], vml::colors::White, vml::colors::White, view);
				vml::DebugRender.DrawLine(AABBoxCollider[3], AABBoxCollider[0], vml::colors::White, vml::colors::White, view);
				vml::DebugRender.DrawLine(AABBoxCollider[4], AABBoxCollider[5], vml::colors::White, vml::colors::White, view);
				vml::DebugRender.DrawLine(AABBoxCollider[5], AABBoxCollider[6], vml::colors::White, vml::colors::White, view);
				vml::DebugRender.DrawLine(AABBoxCollider[6], AABBoxCollider[7], vml::colors::White, vml::colors::White, view);
				vml::DebugRender.DrawLine(AABBoxCollider[7], AABBoxCollider[4], vml::colors::White, vml::colors::White, view);
				*/
				//////////////////////////
				/*
				for (size_t j = 0; j < H; ++j)
				{
					for (size_t i = 0; i < W; ++i)
					{

						int index = i + j * W;

						if (!Blocks[index]->IsInvisible())
						{
							vml::DebugRender.DrawAABBox(Blocks[index]->GetAlignedBoundingBox()[0], Blocks[index]->GetAlignedBoundingBox()[7], vml::colors::Red, view);
						}
					}
				}
				*/

				////////////////////////

				glm::vec3 center = RootModel->GetBoundingBoxCenter() + dirz;
				glm::vec3 he = RootModel->GetBoundingBoxHalfExtents();
				vml::geo3d::collisions::MTV &mtv = player->Mtv;

				if (vml::geo3d::intersections::AABoxVsSphereSAT(player->GetRootModel()->GetPosition(), player->GetRootModel()->GetRadius(),center, he, mtv))
				{

					// if wall is not broken perform collsion test with intact large block wall

					if (!BrokenWall)
					{

					//	vml::os::Trace("%f %f %f\n", mtv.Normal.x, mtv.Normal.y, mtv.Normal.z);

						// special case when copter is being phused by wall

						if (mtv.Normal.x > -vml::math::EPSILON && mtv.Normal.x < vml::math::EPSILON)
						{
							if (mtv.Normal.y > -vml::math::EPSILON && mtv.Normal.y < vml::math::EPSILON)
							{
								float dir=1;
								if (rand() % 2 == 1) dir = -1;

								mtv.Normal.x =  float(dir);
								mtv.Normal.y =  float(dir);
								mtv.Normal.z = 0;

								mtv.SurfaceNormal.x = mtv.Normal.x;
								mtv.SurfaceNormal.y = mtv.Normal.y;
								mtv.SurfaceNormal.z = 0;

							}
						}

						mtv.Normal.z = 0;
						mtv.SurfaceNormal.z = 0;

				//		vml::os::Trace("%f\n", mtv.Distance);
				//		vml::os::Trace("%f %f %f\n", mtv.Normal.x, mtv.Normal.y, mtv.Normal.z);
				//		vml::os::Trace("%f %f %f\n", mtv.SurfaceNormal.x, mtv.SurfaceNormal.y, mtv.SurfaceNormal.z);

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
							if (mtv.SurfaceNormal.x > 0) player->SetBumpFlag(fa2040::CleoCopter::BUMP_RIGHT);
							if (mtv.SurfaceNormal.x < 0) player->SetBumpFlag(fa2040::CleoCopter::BUMP_LEFT);
							if (mtv.SurfaceNormal.y > 0) player->SetBumpFlag(fa2040::CleoCopter::BUMP_UP);
							if (mtv.SurfaceNormal.y < 0) player->SetBumpFlag(fa2040::CleoCopter::BUMP_DOWN);
						}

					}
					else
					{

						// if wall is broken , test each single block fo rcollision

						for (size_t j = 0; j < H; ++j)
						{
							for (size_t i =0; i <W; ++i)
							
							// test only third column

	//						size_t i = W-1;

							if ( i==0 || i==2 || i==W-1 )
							{
							
								int index = i + j * W;

					//			vml::DebugRender.DrawAABBox(Blocks[index]->GetAlignedBoundingBox()[0], Blocks[index]->GetAlignedBoundingBox()[7], vml::colors::Red, view);

								if ( !Blocks[index]->IsInvisible())
								{

								//	vml::DebugRender.DrawAABBox(Blocks[index]->GetAlignedBoundingBox()[0], Blocks[index]->GetAlignedBoundingBox()[7], vml::colors::Red,view);

									center = Blocks[index]->GetBoundingBoxCenter();

									if (Blocks[index]->GetCurrentMeshFrame() == NODAMAGE ||
										Blocks[index]->GetCurrentMeshFrame() == L1DAMAGE ||
										Blocks[index]->GetCurrentMeshFrame() == L2DAMAGE)
									{
										he.x = Blocks[index]->GetBoundingBoxHalfExtents().x;
										he.y = Blocks[index]->GetBoundingBoxHalfExtents().y;
										he.z = Blocks[index]->GetBoundingBoxHalfExtents().z;
									}
									else
									{
										he.x = Blocks[index]->GetBoundingBoxHalfExtents().x*0.25f;
										he.y = Blocks[index]->GetBoundingBoxHalfExtents().y*0.25f;
										he.z = Blocks[index]->GetBoundingBoxHalfExtents().z;
									}

									// use a smaller radius for copter since if its too big it won't pass through

									const glm::vec3 *aobbox = Blocks[index]->GetOrientedBoundingBox();


									if ( vml::geo3d::collisions::AOBBoxVsEllipsoid(view,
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
											if (mtv.SurfaceNormal.x > 0) player->SetBumpFlag(fa2040::CleoCopter::BUMP_RIGHT);
											if (mtv.SurfaceNormal.x < 0) player->SetBumpFlag(fa2040::CleoCopter::BUMP_LEFT);
											if (mtv.SurfaceNormal.y > 0) player->SetBumpFlag(fa2040::CleoCopter::BUMP_UP);
											if (mtv.SurfaceNormal.y < 0) player->SetBumpFlag(fa2040::CleoCopter::BUMP_DOWN);
							
											// exit as soon as we have a bump

											return;
										}
										
									}
										
								}
							}
							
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
			

			// --------------------------------------------------------------
			// ctor / dtor

			Wall()
			{

				Object           = nullptr;
				Blocks           = nullptr;
				BlockDamageState = nullptr;
				BlockDamageCount = nullptr;
				RootModel        = nullptr;
				UpperCollider    = nullptr;
				LowerCollider    = nullptr;
				W                = 0;
				H                = 0;
				BlocksCount      = 0;
				BlockDamageLimit = 500;
				BlockHit         = false;
				BlockWidth		 = 0.0f;
				WallDx			 = 0.0f;
				WallState		 = 0;
				WallSpeed		 = 200.0f;

				// hit anim

				HitAnimState      = false;
				HitAnimIterations = 100;
				HitAnimCounter    = 0;
				BrokenWall		  = false;
				SpawnTimeInterval = 2.0f;

			}

			~Wall()
			{
				if (Blocks) delete[]Blocks;
				if (BlockDamageState) delete[]BlockDamageState;
				if (BlockDamageCount) delete[]BlockDamageCount;

			}

	};
}
