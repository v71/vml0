
#pragma once

namespace fa2040
{
		class BillboardedSmoke
		{
			private:

				// ---------------------------------------------------------------------------

				static const unsigned int MAXPARTICLESCOUNT = 1024 * 8;

				// ---------------------------------------------------------------------------

				struct ParticleSOA
				{
					float		  Position[MAXPARTICLESCOUNT * 3];
					float		  Accelleration[MAXPARTICLESCOUNT * 3];
					float		  Speed[MAXPARTICLESCOUNT * 3];
					float		  LifeSpan[MAXPARTICLESCOUNT];
					float		  InvStartLifeSpan[MAXPARTICLESCOUNT];
					float		  OmegaDir[MAXPARTICLESCOUNT];
					float		  Triangles[MAXPARTICLESCOUNT * 3 * 6];
					float		  UVs[MAXPARTICLESCOUNT * 2 * 6];
					float		  Colors[MAXPARTICLESCOUNT * 2 * 6];
				};

				// ---------------------------------------------------------------------------

				int						        ParticlesCount;
				int							    Availables[MAXPARTICLESCOUNT];
				int							    AvailablesCount;
				float						    SimulationTime;
				float						    Time;
				ParticleSOA					    SOAParticles;
				glm::vec3					    BoundingBoxMin;
				glm::vec3					    BoundingBoxMax;
				glm::vec3					    BoundingBoxCenter;
				glm::vec3					    BoundingBoxExtents;
				vml::textures::Texture		   *Texture;
				std::string					    ResourceFileName;
				std::clock_t				    ClockStart;

				GLuint						    VertexArrayID;
				GLuint						    VertexBufferObject;					// vertex buffer object
				GLuint						    UVBufferObject;						// vertex buffer object
				GLuint						    ColorBufferObject;					// vertex buffer object
				GLuint						    ShaderProgram;
				GLuint						    ColorLocation;
				vml::shaders::GlShaderProgram  *Shader;

				GLuint							ViewMatrixLocation;					// view matrix shader location 
				GLuint							ProjectionMatrixLocation;			// projection matrix shader location
				GLuint							ModelMatrixLocation;
				GLuint							NormalMatrixLocation;
				GLuint							ModelViewMatrixLocation;
				GLuint							ModelViewProjectionMatrixLocation;
				glm::mat4						M, MV, MVP, V;
				glm::mat3						N;

				// ---------------------------------------------------------------------------

				void InitParticles()
				{
					for (size_t i = 0; i < MAXPARTICLESCOUNT; ++i)
					{
						int offset = i * 3;

						SOAParticles.Position[offset] = 0;
						SOAParticles.Position[offset + 1] = 0;
						SOAParticles.Position[offset + 2] = 0;

						// offset = i*4 , offset = i *3 +i 

						SOAParticles.Accelleration[offset] = 0;
						SOAParticles.Accelleration[offset + 1] = 0;
						SOAParticles.Accelleration[offset + 2] = 0;

						SOAParticles.Speed[offset] = 0;
						SOAParticles.Speed[offset + 1] = 0;
						SOAParticles.Speed[offset + 2] = 0;

						SOAParticles.LifeSpan[i] = 0;
						SOAParticles.InvStartLifeSpan[i] = 0;

						SOAParticles.OmegaDir[i] = 0;
					}

					for (size_t i = 0; i < MAXPARTICLESCOUNT * 3 * 6; ++i)
					{
						SOAParticles.Triangles[i] = 0;
					}

					for (size_t i = 0; i < MAXPARTICLESCOUNT * 2 * 6; ++i)
					{
						SOAParticles.UVs[i] = 0;
					}

					for (size_t i = 0; i < MAXPARTICLESCOUNT * 2 * 6; ++i)
					{
						SOAParticles.Colors[i] = 0;
					}

				}

				// ---------------------------------------------------------------------------
				// init shaders

				void InitShader()
				{
					Shader = vml::ShaderStore->TextureShaderAlphaSmoke;

					if (!Shader)
						vml::os::Error("Sparks: cannot load texure shader alpha");

					ShaderProgram = Shader->GetID();

					ViewMatrixLocation = Shader->GetViewMatrixLocation();
					ProjectionMatrixLocation = Shader->GetProjectionMatrixLocation();
					ModelMatrixLocation = Shader->GetModelMatrixLocation();
					NormalMatrixLocation = Shader->GetNormalMatrixLocation();
					ModelViewMatrixLocation = Shader->GetModelViewMatrixLocation();
					ModelViewProjectionMatrixLocation = Shader->GetModelViewProjectionMatrixLocation();
				}

				// ---------------------------------------------------------------------------
				// init buffers

				void InitVBOs()
				{
					glGenVertexArrays(1, &VertexArrayID);
					glBindVertexArray(VertexArrayID);
					glGenBuffers(1, &VertexBufferObject);
					glBindBuffer(GL_ARRAY_BUFFER, VertexBufferObject);
					// Initialize with empty (NULL) buffer : it will be updated later, each frame.
					glBufferData(GL_ARRAY_BUFFER, MAXPARTICLESCOUNT * 3 * 6 * sizeof(GLfloat), NULL, GL_STREAM_DRAW);
					glGenBuffers(1, &UVBufferObject);
					glBindBuffer(GL_ARRAY_BUFFER, UVBufferObject);
					// Initialize with empty (NULL) buffer : it will be updated later, each frame.
					glBufferData(GL_ARRAY_BUFFER, MAXPARTICLESCOUNT * 2 * 6 * sizeof(GLfloat), NULL, GL_STREAM_DRAW);

					glGenBuffers(1, &ColorBufferObject);
					glBindBuffer(GL_ARRAY_BUFFER, ColorBufferObject);
					// Initialize with empty (NULL) buffer : it will be updated later, each frame.
					glBufferData(GL_ARRAY_BUFFER, MAXPARTICLESCOUNT * 2 * 6 * sizeof(GLfloat), NULL, GL_STREAM_DRAW);

				}

				// ---------------------------------------------------------------------------

				void SwapParticles(int n, int i)
				{

					float w;
					int offsetn;
					int offseti;

					offsetn = n * 3;
					offseti = i * 3;

					// swap position

					w = SOAParticles.Position[offsetn];
					SOAParticles.Position[offsetn] = SOAParticles.Position[offseti];
					SOAParticles.Position[offseti] = w;
					w = SOAParticles.Position[offsetn + 1];
					SOAParticles.Position[offsetn + 1] = SOAParticles.Position[offseti + 1];
					SOAParticles.Position[offseti + 1] = w;
					w = SOAParticles.Position[offsetn + 2];
					SOAParticles.Position[offsetn + 2] = SOAParticles.Position[offseti + 2];
					SOAParticles.Position[offseti + 2] = w;

					// swap accelleration

					w = SOAParticles.Accelleration[offsetn];
					SOAParticles.Accelleration[offsetn] = SOAParticles.Accelleration[offseti];
					SOAParticles.Accelleration[offseti] = w;
					w = SOAParticles.Accelleration[offsetn + 1];
					SOAParticles.Accelleration[offsetn + 1] = SOAParticles.Accelleration[offseti + 1];
					SOAParticles.Accelleration[offseti + 1] = w;
					w = SOAParticles.Accelleration[offsetn + 2];
					SOAParticles.Accelleration[offsetn + 2] = SOAParticles.Accelleration[offseti + 2];
					SOAParticles.Accelleration[offseti + 2] = w;

					// swap speed

					w = SOAParticles.Speed[offsetn];
					SOAParticles.Speed[offsetn] = SOAParticles.Speed[offseti];
					SOAParticles.Speed[offseti] = w;
					w = SOAParticles.Speed[offsetn + 1];
					SOAParticles.Speed[offsetn + 1] = SOAParticles.Speed[offseti + 1];
					SOAParticles.Speed[offseti + 1] = w;
					w = SOAParticles.Speed[offsetn + 2];
					SOAParticles.Speed[offsetn + 2] = SOAParticles.Speed[offseti + 2];
					SOAParticles.Speed[offseti + 2] = w;

					// swap lifepsapn

					w = SOAParticles.LifeSpan[n];
					SOAParticles.LifeSpan[n] = SOAParticles.LifeSpan[i];
					SOAParticles.LifeSpan[i] = w;

					// swap lifepsapn

					w = SOAParticles.InvStartLifeSpan[n];
					SOAParticles.InvStartLifeSpan[n] = SOAParticles.InvStartLifeSpan[i];
					SOAParticles.InvStartLifeSpan[i] = w;

					// swap omega velocity

					w = SOAParticles.OmegaDir[n];
					SOAParticles.OmegaDir[n] = SOAParticles.OmegaDir[i];
					SOAParticles.OmegaDir[i] = w;

				}

			public:

				// ---------------------------------------------------------------------------

				glm::vec3 Position;
				float     Speed;
				float     Omega;
				int       State;
				bool	  DrawBoundingBox;
				bool	  DoRotate;
				bool	  Opaque;
				bool	  DisableDepth;
				bool      FrustumCulling;
				bool	  Fade;
				glm::vec3 Accelleration;
				glm::vec3 VelocityDirection;
				float     SpawnTimeInterval;
				float	  DeltaTime;
				float	  LifeSpan;
				float     StartQuadSize;
				float	  EndQuadSize;

				// ---------------------------------------------------------------------------

				void Init(const std::string &resourcefilename)
				{

					ParticlesCount = 0;
					SimulationTime = 0;
					AvailablesCount = MAXPARTICLESCOUNT;

					// create available array

					for (size_t i = 0; i < AvailablesCount; ++i)
						Availables[i] = i;

					// init particle

					InitParticles();

					// Init shaders

					InitShader();

					// init buffers

					InitVBOs();

					// init textures

					ResourceFileName = resourcefilename;

					Texture = vml::TextureStore->Load(ResourceFileName);

					// stup matrices

					M = glm::mat4(1.0f);
					N = glm::mat3(1.0f);
					V = glm::mat4(1.0f);
					MV = glm::mat4(1.0f);
					MVP = glm::mat4(1.0f);

				}

				// ---------------------------------------------------------------------------

				void AddPArticle(const float p0x, const float p0y, const float p0z,
								const float accx, const float accy, const float accz,
								const float speedx, const float speedy, const float speedz)
				{

					// fetch first available particle position
					// removing it from the top of available array

					if (AvailablesCount > 0)
					{
						// add new particle

						int offset = ParticlesCount * 3;

						SOAParticles.Position[offset    ] = p0x;
						SOAParticles.Position[offset + 1] = p0y;
						SOAParticles.Position[offset + 2] = p0z;

						// since color has 4 components :
						// ParticlesCount*4 -> ParticlesCount*3 + ParticlesCount -> offset +ParticlesCount

						SOAParticles.Accelleration[offset    ] = accx;
						SOAParticles.Accelleration[offset + 1] = accy;
						SOAParticles.Accelleration[offset + 2] = accz;

						SOAParticles.Speed[offset    ] = speedx;
						SOAParticles.Speed[offset + 1] = speedy;
						SOAParticles.Speed[offset + 2] = speedz;

						SOAParticles.LifeSpan[ParticlesCount] = LifeSpan;
						SOAParticles.InvStartLifeSpan[ParticlesCount] = 1.0f / SOAParticles.LifeSpan[ParticlesCount];

						SOAParticles.OmegaDir[ParticlesCount] = (rand() % 2) == 0 ? Omega : -Omega;

						// increase particles count

						ParticlesCount++;

						// remove particle from top of available array

						int n = AvailablesCount - 1;
						int t = Availables[n];
						Availables[n] = Availables[0];
						Availables[0] = t;
						AvailablesCount--;

					}

				}

				// ---------------------------------------------------------------------------

				void Reset()
				{
					ParticlesCount = 0;
					AvailablesCount = MAXPARTICLESCOUNT;
					for (size_t i = 0; i < AvailablesCount; ++i)
						Availables[i] = i;
					SimulationTime = 0;
				}

				void Extinguish()
				{
					State = 0;
				}

				void FlameOn()
				{
					if (State == 0) 
						 State = 1; 
					else
					if (State == 1) 
						State = 0; 
				}

				void ForceFlameOn()
				{
					State = 1;
					Reset();
				}

				void ForceFlameOff()
				{
					State = 0;
					Reset();
				}

				// ---------------------------------------------------------------------------

				void Update(float dt)
				{

					DeltaTime = dt;

					if (State == 1)
					{

						if ((std::clock() - ClockStart) / (double)CLOCKS_PER_SEC > SpawnTimeInterval)
						{
							SimulationTime = 0.0f;

							ClockStart = std::clock();

							AddPArticle(Position.x, Position.y, Position.z,
										Accelleration.x, Accelleration.y, Accelleration.z,
										Speed*VelocityDirection.x, Speed*VelocityDirection.y, Speed*VelocityDirection.z);
						}

					}

					for (size_t i = 0; i < ParticlesCount; ++i)
					{

						int offset = i * 3;

						SOAParticles.Speed[offset    ] += SOAParticles.Accelleration[offset    ] * DeltaTime;
						SOAParticles.Speed[offset + 1] += SOAParticles.Accelleration[offset + 1] * DeltaTime;
						SOAParticles.Speed[offset + 2] += SOAParticles.Accelleration[offset + 2] * DeltaTime;

						SOAParticles.Position[offset    ] += (SOAParticles.Speed[offset    ]) * DeltaTime;
						SOAParticles.Position[offset + 1] += (SOAParticles.Speed[offset + 1]) * DeltaTime;
						SOAParticles.Position[offset + 2] += (SOAParticles.Speed[offset + 2]) * DeltaTime;

						SOAParticles.LifeSpan[i] -= DeltaTime;

						//if (SOAParticles.Position[offset + 1] < 0)
						{
					//		SOAParticles.Speed[offset + 1] *= -1;
						}
					}

					// update double buffering

					for (size_t i = 0; i < ParticlesCount; ++i)
					{

						if (SOAParticles.LifeSpan[i] < 0)
						{
							// remove dead particle from particles array

							int n = ParticlesCount - 1;

							// swap particles 

							SwapParticles(n, i);

							// decrease particles count

							ParticlesCount--;

							// make it available putting 
							// back in the availability array

							Availables[AvailablesCount++] = n;
						}

					}

					SimulationTime += DeltaTime;

					// globalm time
					
					Time += DeltaTime;

				}

				// ---------------------------------------------------------------
				// 

				void Draw(vml::views::View *view)
				{

					if (ParticlesCount == 0) return;

					// particles tranform matrix computation

					float x0, y0, z0;
					float a11, a12;
					float a21, a22;
					float a31, a32;
					float rad;
					float cosx;
					float sinx;
					float sx, sy;

					int offset;
					int offset1_0;
					int offset1_1;
					int offset1_2;
					int offset1_3;
					int offset1_4;
					int offset1_5;
					int offset2_0;
					int offset2_1;
					int offset2_2;
					int offset2_3;
					int offset2_4;
					int offset2_5;

					const float *v;

					v = view->GetVptr();

					a11 = v[0]; a12 = v[1];		//a13 = v[2];
					a21 = v[4]; a22 = v[5];		//a23 = v[6];
					a31 = v[8]; a32 = v[9];		//a33 = v[10];

					BoundingBoxMin.x = FLT_MAX;
					BoundingBoxMin.y = FLT_MAX;
					BoundingBoxMin.z = FLT_MAX;

					BoundingBoxMax.x = -FLT_MAX;
					BoundingBoxMax.y = -FLT_MAX;
					BoundingBoxMax.z = -FLT_MAX;
					
					for (size_t i = 0; i < ParticlesCount; ++i)
					{

						offset = i * 3;

						x0 = SOAParticles.Position[offset];
						y0 = SOAParticles.Position[offset + 1];
						z0 = SOAParticles.Position[offset + 2];

						offset = i * 6;

						// hard coded adressed

						offset1_0 = offset * 3;
						offset1_1 = offset1_0 + 3;
						offset1_2 = offset1_0 + 6;
						offset1_3 = offset1_0 + 9;
						offset1_4 = offset1_0 + 12;
						offset1_5 = offset1_0 + 15;

						offset2_0 = offset * 2;
						offset2_1 = offset2_0 + 2;
						offset2_2 = offset2_0 + 4;
						offset2_3 = offset2_0 + 6;
						offset2_4 = offset2_0 + 8;
						offset2_5 = offset2_0 + 10;

						// smoke puff rotation

						if (DoRotate)
						{
							rad = Time * SOAParticles.OmegaDir[i] * vml::math::DEGTORAD;
							cosx = cos(rad);
							sinx = sin(rad);
						}
						else
						{
							cosx = 1;
							sinx = 0;
						}

						// compute linera gradient

						float ds = (LifeSpan - SOAParticles.LifeSpan[i]) / LifeSpan;

						if (ds > -vml::math::EPSILON && ds < vml::math::EPSILON)
							ds = vml::math::EPSILON;

						// smoke puff scaling
					
						sx = StartQuadSize + (EndQuadSize-StartQuadSize)*ds;
						sy = sx;

						// smokde puff fading

						float col = 1;

						if (Fade)
						{
							col = (1 - ds);
	//						col = exp(-ds*5);

//							col = 1- ds;
						}

						// compute quad

						float a0x = sx * cosx;
						float a0y = sy * sinx;
						float b0x = sx * sinx;
						float b0y = sy * cosx;

						float k0 = a0x * a11;
						float k1 = a0x * a21;
						float k2 = a0x * a31;
						float q0 = a0y * a11;
						float q1 = a0y * a21;
						float q2 = a0y * a31;
						float r0 = b0x * a12;
						float r1 = b0x * a22;
						float r2 = b0x * a32;
						float t0 = b0y * a12;
						float t1 = b0y * a22;
						float t2 = b0y * a32;

						SOAParticles.Triangles[offset1_0    ] = -k0 + q0 - r0 - t0 + x0;
						SOAParticles.Triangles[offset1_0 + 1] = -k1 + q1 - r1 - t1 + y0;
						SOAParticles.Triangles[offset1_0 + 2] = -k2 + q2 - r2 - t2 + z0;
						SOAParticles.Triangles[offset1_1    ] =  k0 + q0 + r0 - t0 + x0;
						SOAParticles.Triangles[offset1_1 + 1] =  k1 + q1 + r1 - t1 + y0;
						SOAParticles.Triangles[offset1_1 + 2] =  k2 + q2 + r2 - t2 + z0;
						SOAParticles.Triangles[offset1_2    ] =  k0 - q0 + r0 + t0 + x0;
						SOAParticles.Triangles[offset1_2 + 1] =  k1 - q1 + r1 + t1 + y0;
						SOAParticles.Triangles[offset1_2 + 2] =  k2 - q2 + r2 + t2 + z0;

						SOAParticles.UVs[offset2_0    ] = 1;
						SOAParticles.UVs[offset2_0 + 1] = 0;
						SOAParticles.UVs[offset2_1    ] = 1;
						SOAParticles.UVs[offset2_1 + 1] = 1;
						SOAParticles.UVs[offset2_2    ] = 0;
						SOAParticles.UVs[offset2_2 + 1] = 1;

						SOAParticles.Colors[offset2_0    ] = col;
						SOAParticles.Colors[offset2_0 + 1] = col;
						SOAParticles.Colors[offset2_1    ] = col;
						SOAParticles.Colors[offset2_1 + 1] = col;
						SOAParticles.Colors[offset2_2    ] = col;
						SOAParticles.Colors[offset2_2 + 1] = col;

						// second triangle

						SOAParticles.Triangles[offset1_3    ] = SOAParticles.Triangles[offset1_0    ];
						SOAParticles.Triangles[offset1_3 + 1] = SOAParticles.Triangles[offset1_0 + 1];
						SOAParticles.Triangles[offset1_3 + 2] = SOAParticles.Triangles[offset1_0 + 2];
						SOAParticles.Triangles[offset1_4    ] = SOAParticles.Triangles[offset1_2    ];
						SOAParticles.Triangles[offset1_4 + 1] = SOAParticles.Triangles[offset1_2 + 1];
						SOAParticles.Triangles[offset1_4 + 2] = SOAParticles.Triangles[offset1_2 + 2];
						SOAParticles.Triangles[offset1_5    ] = -k0 - q0 - r0 + t0 + x0;
						SOAParticles.Triangles[offset1_5 + 1] = -k1 - q1 - r1 + t1 + y0;
						SOAParticles.Triangles[offset1_5 + 2] = -k2 - q2 - r2 + t2 + z0;

						SOAParticles.UVs[offset2_3    ] = 1;
						SOAParticles.UVs[offset2_3 + 1] = 0;
						SOAParticles.UVs[offset2_4    ] = 0;
						SOAParticles.UVs[offset2_4 + 1] = 1;
						SOAParticles.UVs[offset2_5    ] = 0;
						SOAParticles.UVs[offset2_5 + 1] = 0;

						SOAParticles.Colors[offset2_3    ] = col;
						SOAParticles.Colors[offset2_3 + 1] = col;
						SOAParticles.Colors[offset2_4    ] = col;
						SOAParticles.Colors[offset2_4 + 1] = col;
						SOAParticles.Colors[offset2_5    ] = col;
						SOAParticles.Colors[offset2_5 + 1] = col;

						// compute bounding box

						if (SOAParticles.Triangles[offset1_0    ] < BoundingBoxMin.x) BoundingBoxMin.x = SOAParticles.Triangles[offset1_0];
						if (SOAParticles.Triangles[offset1_0 + 1] < BoundingBoxMin.y) BoundingBoxMin.y = SOAParticles.Triangles[offset1_0 + 1];
						if (SOAParticles.Triangles[offset1_0 + 2] < BoundingBoxMin.z) BoundingBoxMin.z = SOAParticles.Triangles[offset1_0 + 2];
						if (SOAParticles.Triangles[offset1_0    ] > BoundingBoxMax.x) BoundingBoxMax.x = SOAParticles.Triangles[offset1_0];
						if (SOAParticles.Triangles[offset1_0 + 1] > BoundingBoxMax.y) BoundingBoxMax.y = SOAParticles.Triangles[offset1_0 + 1];
						if (SOAParticles.Triangles[offset1_0 + 2] > BoundingBoxMax.z) BoundingBoxMax.z = SOAParticles.Triangles[offset1_0 + 2];

						if (SOAParticles.Triangles[offset1_1    ] < BoundingBoxMin.x) BoundingBoxMin.x = SOAParticles.Triangles[offset1_1];
						if (SOAParticles.Triangles[offset1_1 + 1] < BoundingBoxMin.y) BoundingBoxMin.y = SOAParticles.Triangles[offset1_1 + 1];
						if (SOAParticles.Triangles[offset1_1 + 2] < BoundingBoxMin.z) BoundingBoxMin.z = SOAParticles.Triangles[offset1_1 + 2];
						if (SOAParticles.Triangles[offset1_1    ] > BoundingBoxMax.x) BoundingBoxMax.x = SOAParticles.Triangles[offset1_1];
						if (SOAParticles.Triangles[offset1_1 + 1] > BoundingBoxMax.y) BoundingBoxMax.y = SOAParticles.Triangles[offset1_1 + 1];
						if (SOAParticles.Triangles[offset1_1 + 2] > BoundingBoxMax.z) BoundingBoxMax.z = SOAParticles.Triangles[offset1_1 + 2];

						if (SOAParticles.Triangles[offset1_2    ] < BoundingBoxMin.x) BoundingBoxMin.x = SOAParticles.Triangles[offset1_2];
						if (SOAParticles.Triangles[offset1_2 + 1] < BoundingBoxMin.y) BoundingBoxMin.y = SOAParticles.Triangles[offset1_2 + 1];
						if (SOAParticles.Triangles[offset1_2 + 2] < BoundingBoxMin.z) BoundingBoxMin.z = SOAParticles.Triangles[offset1_2 + 2];
						if (SOAParticles.Triangles[offset1_2    ] > BoundingBoxMax.x) BoundingBoxMax.x = SOAParticles.Triangles[offset1_2];
						if (SOAParticles.Triangles[offset1_2 + 1] > BoundingBoxMax.y) BoundingBoxMax.y = SOAParticles.Triangles[offset1_2 + 1];
						if (SOAParticles.Triangles[offset1_2 + 2] > BoundingBoxMax.z) BoundingBoxMax.z = SOAParticles.Triangles[offset1_2 + 2];

						// second triangle

						if (SOAParticles.Triangles[offset1_3    ] < BoundingBoxMin.x) BoundingBoxMin.x = SOAParticles.Triangles[offset1_3];
						if (SOAParticles.Triangles[offset1_3 + 1] < BoundingBoxMin.y) BoundingBoxMin.y = SOAParticles.Triangles[offset1_3 + 1];
						if (SOAParticles.Triangles[offset1_3 + 2] < BoundingBoxMin.z) BoundingBoxMin.z = SOAParticles.Triangles[offset1_3 + 2];
						if (SOAParticles.Triangles[offset1_3    ] > BoundingBoxMax.x) BoundingBoxMax.x = SOAParticles.Triangles[offset1_3];
						if (SOAParticles.Triangles[offset1_3 + 1] > BoundingBoxMax.y) BoundingBoxMax.y = SOAParticles.Triangles[offset1_3 + 1];
						if (SOAParticles.Triangles[offset1_3 + 2] > BoundingBoxMax.z) BoundingBoxMax.z = SOAParticles.Triangles[offset1_3 + 2];

						if (SOAParticles.Triangles[offset1_4    ] < BoundingBoxMin.x) BoundingBoxMin.x = SOAParticles.Triangles[offset1_4];
						if (SOAParticles.Triangles[offset1_4 + 1] < BoundingBoxMin.y) BoundingBoxMin.y = SOAParticles.Triangles[offset1_4 + 1];
						if (SOAParticles.Triangles[offset1_4 + 2] < BoundingBoxMin.z) BoundingBoxMin.z = SOAParticles.Triangles[offset1_4 + 2];
						if (SOAParticles.Triangles[offset1_4    ] > BoundingBoxMax.x) BoundingBoxMax.x = SOAParticles.Triangles[offset1_4];
						if (SOAParticles.Triangles[offset1_4 + 1] > BoundingBoxMax.y) BoundingBoxMax.y = SOAParticles.Triangles[offset1_4 + 1];
						if (SOAParticles.Triangles[offset1_4 + 2] > BoundingBoxMax.z) BoundingBoxMax.z = SOAParticles.Triangles[offset1_4 + 2];

						if (SOAParticles.Triangles[offset1_5    ] < BoundingBoxMin.x) BoundingBoxMin.x = SOAParticles.Triangles[offset1_5];
						if (SOAParticles.Triangles[offset1_5 + 1] < BoundingBoxMin.y) BoundingBoxMin.y = SOAParticles.Triangles[offset1_5 + 1];
						if (SOAParticles.Triangles[offset1_5 + 2] < BoundingBoxMin.z) BoundingBoxMin.z = SOAParticles.Triangles[offset1_5 + 2];
						if (SOAParticles.Triangles[offset1_5    ] > BoundingBoxMax.x) BoundingBoxMax.x = SOAParticles.Triangles[offset1_5];
						if (SOAParticles.Triangles[offset1_5 + 1] > BoundingBoxMax.y) BoundingBoxMax.y = SOAParticles.Triangles[offset1_5 + 1];
						if (SOAParticles.Triangles[offset1_5 + 2] > BoundingBoxMax.z) BoundingBoxMax.z = SOAParticles.Triangles[offset1_5 + 2];

					}

					// compute bounding box metrics

					BoundingBoxCenter = (BoundingBoxMax + BoundingBoxMin)*0.5f;
					BoundingBoxExtents = (BoundingBoxMax - BoundingBoxMin)*0.5f;

					// if frustum culling is enabled , cull smoke if it is outside frusutm

					if (FrustumCulling)
					{

						int retval = vml::views::frustum3d::TestAABBox(view->GetFrustumPlanes(), BoundingBoxCenter, BoundingBoxExtents);

						if (retval == 0)
							return;

						if (DrawBoundingBox)
						{
							if (retval == 1) vml::DebugRender.DrawAABBox(view, BoundingBoxMin, BoundingBoxMax, vml::colors::Green);
							if (retval == 2) vml::DebugRender.DrawAABBox(view, BoundingBoxMin, BoundingBoxMax, vml::colors::Yellow);
						}
					}

					// if we get here, draw the smoke

					glBindVertexArray(VertexArrayID);

					// Buffer orphaning, a common way to improve streaming perf. See above link for details.

					glBindBuffer(GL_ARRAY_BUFFER, VertexBufferObject);
					glBufferData(GL_ARRAY_BUFFER, MAXPARTICLESCOUNT * 3 * 6 * sizeof(GLfloat), NULL, GL_STREAM_DRAW);
					glBufferSubData(GL_ARRAY_BUFFER, 0, ParticlesCount * 6 * 3 * sizeof(GLfloat), &SOAParticles.Triangles[0]);

					// Buffer orphaning, a common way to improve streaming perf. See above link for details.

					glBindBuffer(GL_ARRAY_BUFFER, UVBufferObject);
					glBufferData(GL_ARRAY_BUFFER, MAXPARTICLESCOUNT * 2 * 6 * sizeof(GLfloat), NULL, GL_STREAM_DRAW);
					glBufferSubData(GL_ARRAY_BUFFER, 0, ParticlesCount * 6 * 2 * sizeof(GLfloat), &SOAParticles.UVs[0]);

					// Buffer orphaning, a common way to improve streaming perf. See above link for details.

					glBindBuffer(GL_ARRAY_BUFFER, ColorBufferObject);
					glBufferData(GL_ARRAY_BUFFER, MAXPARTICLESCOUNT * 2 * 6 * sizeof(GLfloat), NULL, GL_STREAM_DRAW);
					glBufferSubData(GL_ARRAY_BUFFER, 0, ParticlesCount * 6 * 2 * sizeof(GLfloat), &SOAParticles.Colors[0]);

					// 2nd attribute buffer : positions of particles' centers

					glEnableVertexAttribArray(vml::shaders::GlShaderProgram::ATTRIBUTE_POSITION);
					glBindBuffer(GL_ARRAY_BUFFER, VertexBufferObject);
					glVertexAttribPointer(vml::shaders::GlShaderProgram::ATTRIBUTE_POSITION,        // attribute. No particular reason for 1, but must match the layout in the shader.
						3,														// size : x + y + z 
						GL_FLOAT,													// type
						GL_FALSE,													// normalized?
						0,														// stride
						(void*)0													// array buffer offset
					);

					// 3rd attribute buffer : particles' colors

					glEnableVertexAttribArray(vml::shaders::GlShaderProgram::ATTRIBUTE_TEXCOORD);
					glBindBuffer(GL_ARRAY_BUFFER, UVBufferObject);
					glVertexAttribPointer(vml::shaders::GlShaderProgram::ATTRIBUTE_TEXCOORD,        // attribute. No particular reason for 1, but must match the layout in the shader.
						2,															// size : u,v
						GL_FLOAT,													// type
						GL_TRUE,												    // normalized?
						0,															// stride
						(void*)0												    // array buffer offset
					);

					// 3rd attribute buffer : particles' colors

					glEnableVertexAttribArray(vml::shaders::GlShaderProgram::ATTRIBUTE_COLOR);
					glBindBuffer(GL_ARRAY_BUFFER, ColorBufferObject);
					glVertexAttribPointer(vml::shaders::GlShaderProgram::ATTRIBUTE_COLOR,        // attribute. No particular reason for 1, but must match the layout in the shader.
						2,															// size : a + b
						GL_FLOAT,													// type
						GL_TRUE,												    // normalized?
						0,															// stride
						(void*)0												    // array buffer offset
					);

					// use shader

					glUseProgram(ShaderProgram);

					glUniformMatrix4fv(ViewMatrixLocation, 1, GL_FALSE, view->GetVptr());
					glUniformMatrix4fv(ProjectionMatrixLocation, 1, GL_FALSE, view->GetPptr());
					glUniformMatrix4fv(ModelMatrixLocation, 1, GL_FALSE, glm::value_ptr(M));
					glUniformMatrix4fv(NormalMatrixLocation, 1, GL_FALSE, glm::value_ptr(N));
					glUniformMatrix4fv(ModelViewMatrixLocation, 1, GL_FALSE, glm::value_ptr(MV));
					glUniformMatrix4fv(ModelViewProjectionMatrixLocation, 1, GL_FALSE, view->GetVPptr());

					glActiveTexture(GL_TEXTURE0);
					glBindTexture(GL_TEXTURE_2D, Texture->GetID());

					glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
					glDisable(GL_CULL_FACE);
					glEnable(GL_BLEND);
					glEnable(GL_TEXTURE_2D);

					if (DisableDepth)
						glDisable(GL_DEPTH_TEST);
					else
						glEnable(GL_DEPTH_TEST);

					if (!Opaque)
						glBlendFunc(GL_SRC_ALPHA, GL_ONE);
					else
						glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

					glDepthMask(GL_FALSE);

					glDrawArrays(GL_TRIANGLES, 0, ParticlesCount * 6);

					glDepthMask(GL_TRUE);

					if (DisableDepth)
						glEnable(GL_DEPTH_TEST);

					glEnable(GL_CULL_FACE);
					glDisable(GL_BLEND);
					glDisable(GL_TEXTURE_2D);

					glBindTexture(GL_TEXTURE_2D, 0);
					glBindVertexArray(0);
					glBindBuffer(GL_ARRAY_BUFFER, 0);
					glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
					glUseProgram(0);
				}

				// ---------------------------------------------------------------------------

				int GetMaxParticlesCount() const { return MAXPARTICLESCOUNT; }
				int GetParticlesCount() const { return ParticlesCount; }
				int GetAvailablesCount() const { return AvailablesCount; }

				// ---------------------------------------------------------------------------

				BillboardedSmoke(const BillboardedSmoke&) = delete;
				BillboardedSmoke& operator=(const BillboardedSmoke&) = delete;

				// ---------------------------------------------------------------------------
				// ctor / dtor

				BillboardedSmoke()
				{
					SimulationTime   = 0;
					ParticlesCount   = 0;
					AvailablesCount  = 0;
					BoundingBoxMin   = glm::vec3(0, 0, 0);
					BoundingBoxMax   = glm::vec3(0, 0, 0);
					State			 = 0;
					ResourceFileName = "";
			
					VertexArrayID      = 0;
					VertexBufferObject = 0;
					UVBufferObject     = 0;
					ColorBufferObject  = 0;
					ShaderProgram      = 0;
					ColorLocation      = 0;
					Shader             = nullptr;
					Texture            = nullptr;

					ViewMatrixLocation              = 0;		// view matrix shader location 
					ProjectionMatrixLocation        = 0;		// projection matrix shader location
					ModelMatrixLocation             = 0;
					NormalMatrixLocation            = 0;
					ModelViewMatrixLocation         = 0;
					ModelViewProjectionMatrixLocation = 0;

					Position          = glm::vec3(0, 0, 0);
					Accelleration     = glm::vec3(0, 0, 0);
					VelocityDirection = glm::vec3(0, 1, 0);
					Time              = 0;
					Speed             = 80.0f;
					DeltaTime         = 0;
					Omega             = 100.0f;
					SpawnTimeInterval = 0.5;
					LifeSpan          = 0.15;
					StartQuadSize	  = 1;
					EndQuadSize		  = 1;
					DrawBoundingBox   = false;
					FrustumCulling    = true;
					DoRotate          = true;
					Opaque            = false;
					DisableDepth      = false;
					Fade			  = true;
				}

				~BillboardedSmoke()
				{
					if (VertexArrayID) { glDeleteVertexArrays(1, &VertexArrayID); VertexArrayID = 0; }
					if (VertexBufferObject) { glDeleteBuffers(1, &VertexBufferObject); VertexBufferObject = 0; }
					if (UVBufferObject) { glDeleteBuffers(1, &UVBufferObject); UVBufferObject = 0; }
					if (Texture) { vml::TextureStore->UnLoad(ResourceFileName); }
				}

		};
}


