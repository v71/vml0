#pragma once

//////////////////////////////////////////////////////////////////////////////////////////
// spark emitter

namespace vml
{
	namespace overlays
	{

			class TexturedParticleEmitter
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
						float		  Triangles[MAXPARTICLESCOUNT * 3 * 6];
						float		  UVs[MAXPARTICLESCOUNT * 2 * 6];
					};

					// ---------------------------------------------------------------------------

					int						        ParticlesCount;
					int							    Availables[MAXPARTICLESCOUNT];
					int							    AvailablesCount;
					float						    SimulationTime;
					ParticleSOA					    SOAParticles;
					glm::vec3					    BoundingBoxMin;
					glm::vec3					    BoundingBoxMax;
					glm::vec3					    BoundingBoxCenter;
					glm::vec3					    BoundingBoxExtents;
					bool						    FrustumCulling;
					vml::textures::Texture		   *Texture;
					float						    DeltaTime;
					std::string					    ResourceFileName;

					GLuint						    VertexArrayID;
					GLuint						    VertexBufferObject;					// vertex buffer object
					GLuint						    UVBufferObject;						// vertex buffer object
					GLuint						    ShaderProgram;
					vml::shaders::GlShaderProgram  *Shader;

					GLuint							ViewMatrixLocation;					// view matrix shader location 
					GLuint							ProjectionMatrixLocation;			// projection matrix shader location
					GLuint							ModelMatrixLocation;
					GLuint							NormalMatrixLocation;
					GLuint							ModelViewMatrixLocation;
					GLuint							ModelViewProjectionMatrixLocation;
					glm::mat4						M, MV, MVP, V;
					glm::mat3						N;
					glm::vec3						Position;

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

						}

						for (size_t i = 0; i < MAXPARTICLESCOUNT * 3 * 6; ++i)
							SOAParticles.Triangles[i] = 0;

						for (size_t i = 0; i < MAXPARTICLESCOUNT * 2 * 6; ++i)
							SOAParticles.UVs[i] = 0;

					}

					// ---------------------------------------------------------------------------
					// init shaders

					void InitShader()
					{
						Shader = vml::ShaderStore->TextureShaderAlpha;

						if (!Shader)
							vml::os::Error("Sparks: cannot load texure shader alpha");

						ShaderProgram = Shader->GetID();

						ViewMatrixLocation                = Shader->GetViewMatrixLocation();
						ProjectionMatrixLocation          = Shader->GetProjectionMatrixLocation();
						ModelMatrixLocation               = Shader->GetModelMatrixLocation();
						NormalMatrixLocation              = Shader->GetNormalMatrixLocation();
						ModelViewMatrixLocation           = Shader->GetModelViewMatrixLocation();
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

					}

					// ---------------------------------------------------------------------------

					void AddPArticle(const float p0x, const float p0y, const float p0z,
									 const float accx, const float accy, const float accz,
									 const float speedx, const float speedy, const float speedz,
									 float lifespan)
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

							SOAParticles.LifeSpan[ParticlesCount] = lifespan;
							SOAParticles.InvStartLifeSpan[ParticlesCount] = 1.0f / lifespan;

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

				public:

					// ---------------------------------------------------------------------------

					float							Elongazion;

					// ---------------------------------------------------------------------------

					void Init(const std::string &resourcefilename)
					{

						if ( resourcefilename.size()==0 )
							vml::os::Error("Sparks: resource filename is empty");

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

//						vml::os::Trace("resource file name %s\n", ResourceFileName.c_str());
//						vml::os::Trace("texture resource file name %s\n", Texture->GetResourceFileName().c_str());

						// attenzione sistemare questa funzione il nome del file deve essere 
						// inserito con tutto il path, modificare il texturestore

						ResourceFileName = Texture->GetResourceFileName().c_str();

						// setup matrices

						M   = glm::mat4(1.0f);
						N   = glm::mat3(1.0f);
						V   = glm::mat4(1.0f);
						MV  = glm::mat4(1.0f);
						MVP = glm::mat4(1.0f);

					}

					// ---------------------------------------------------------------------------

					void AddSphereEmitter(const unsigned int points,
										  const float scale,
										  const float v0,
										  const float dv,
										  const glm::vec3 &s0,
										  const float lifespan,
										  const glm::vec3 &offset,
										  float elongazion,
										  const glm::vec3 &gravity = glm::vec3(0, -9.8f, 0))
					{
						int   i, j;
						int   lenght;
						float t1, t2;
						float deltaT, deltaF;
						float c1, s1, c2, s2;
						float r;
						float p0x, p0y, p0z;

						SimulationTime = 0;

						Position = s0;

						Elongazion = elongazion;

						lenght = points / 2;

						deltaF = (vml::math::PI) / (float)lenght;

						deltaT = (vml::math::PIMUL2) / (float)points;

						t1 = vml::math::PI * 0.5f;

						for (j = 0; j <= lenght; j++)
						{

							c1 = cos(t1);
							s1 = sin(t1);

							t2 = 0.0f;

							for (i = 0; i < points; i++)
							{

								s2 = sin(t2);
								c2 = cos(t2);

								p0x = c1 * c2;
								p0y = s1;
								p0z = -c1 * s2;

								r = (1 - dv) + (((float)rand()) / (float)RAND_MAX) * (dv - (1 - dv));

								//	r = dv * (float)rand() / (float)RAND_MAX;

								//	r = 1;

								AddPArticle(p0x*scale + s0.x, p0y*scale + s0.y, p0z*scale + s0.z,
											gravity.x, gravity.y, gravity.z,
											v0 * (p0x + offset.x)* r , v0 * (p0y + offset.y)* r, v0 * (p0z + offset.z)* r,
											lifespan);

								t2 += deltaT;

							}

							t1 += deltaF;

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

					// ---------------------------------------------------------------------------

					void Update(float dt )
					{
						if (ParticlesCount == 0) return;

						DeltaTime=dt;

						for (size_t i = 0; i < ParticlesCount; ++i)
						{

							int offset = i * 3;

							SOAParticles.Speed[offset    ] += SOAParticles.Accelleration[offset    ] * dt;
							SOAParticles.Speed[offset + 1] += SOAParticles.Accelleration[offset + 1] * dt;
							SOAParticles.Speed[offset + 2] += SOAParticles.Accelleration[offset + 2] * dt;

							SOAParticles.Position[offset    ] += (SOAParticles.Speed[offset    ]) * dt;
							SOAParticles.Position[offset + 1] += (SOAParticles.Speed[offset + 1]) * dt;
							SOAParticles.Position[offset + 2] += (SOAParticles.Speed[offset + 2]) * dt;

							SOAParticles.LifeSpan[i] -= dt;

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

						SimulationTime += dt;

					}

					// ---------------------------------------------------------------
					// 

					void Draw(vml::views::View *view)
					{
						
						if (ParticlesCount == 0) return;

						if (FrustumCulling)
						{
							BoundingBoxMin.x = FLT_MAX;
							BoundingBoxMin.y = FLT_MAX;
							BoundingBoxMin.z = FLT_MAX;

							BoundingBoxMax.x = -FLT_MAX;
							BoundingBoxMax.y = -FLT_MAX;
							BoundingBoxMax.z = -FLT_MAX;

							for (size_t i = 0; i < ParticlesCount; ++i)
							{
								int offset = i * 3;

								float px = SOAParticles.Position[offset];
								float py = SOAParticles.Position[offset + 1];
								float pz = SOAParticles.Position[offset + 2];

								if (px < BoundingBoxMin.x) BoundingBoxMin.x = px;
								if (py < BoundingBoxMin.y) BoundingBoxMin.y = py;
								if (pz < BoundingBoxMin.z) BoundingBoxMin.z = pz;

								if (px > BoundingBoxMax.x) BoundingBoxMax.x = px;
								if (py > BoundingBoxMax.y) BoundingBoxMax.y = py;
								if (pz > BoundingBoxMax.z) BoundingBoxMax.z = pz;
							}

							BoundingBoxCenter = (BoundingBoxMax + BoundingBoxMin)*0.5f;
							BoundingBoxExtents = (BoundingBoxMax - BoundingBoxMin)*0.5f;

							if (vml::views::frustum3d::TestAABBox(view->GetFrustumPlanes(), BoundingBoxCenter, BoundingBoxExtents) == 0)
								return;
						}

						// particles tranform matrix computation

						float x0, y0, z0;
						float vx, vy, vz;
						float x1, y1, z1;
						float cx, cy, cz;
						float dirx, diry, dirz;
						float denum;
						float speed;
						float k, dt;
						float cosA;
						float se;
						float a11, a12;
						float a21, a22;
						float a31, a32;
						float sx, sy;
						float k0, k1;
						float q0, q1;
						float w0, w1;
						float a0, b0, c0;
						float d0, e0, f0;
						glm::vec3 side;
						glm::vec3 up;
						glm::vec3 axis;
						glm::vec3 n;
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

						dt = DeltaTime;

						up.x = 0;
						up.y = 1;
						up.z = 0;

						for (size_t i = 0; i < ParticlesCount; ++i)
						{

							offset = i * 3;

							vx = SOAParticles.Speed[offset    ] * dt;
							vy = SOAParticles.Speed[offset + 1] * dt;
							vz = SOAParticles.Speed[offset + 2] * dt;

							speed = sqrtf(vx * vx + vy * vy + vz * vz);

							x0 = SOAParticles.Position[offset   ];
							y0 = SOAParticles.Position[offset + 1];
							z0 = SOAParticles.Position[offset + 2];

							// normalize speed

							dirx = SOAParticles.Accelleration[offset    ] * dt * dt + vx;
							diry = SOAParticles.Accelleration[offset + 1] * dt * dt + vy;
							dirz = SOAParticles.Accelleration[offset + 2] * dt * dt + vz;

							denum = sqrtf(dirx * dirx + diry * diry + dirz * dirz);

							if (denum > -vml::math::EPSILON && denum < vml::math::EPSILON)
								denum = 1.0f / vml::math::EPSILON;

							denum = 1.0f / denum;

							// orient  particle accorind to speed direction vector

							dirx *= denum;
							diry *= denum;
							dirz *= denum;

							se = speed * Elongazion * SOAParticles.LifeSpan[i];

							x1 = x0 + dirx * se;
							y1 = y0 + diry * se;
							z1 = z0 + dirz * se;

							cx = (x0 + x1) * 0.5f;
							cy = (y0 + y1) * 0.5f;
							cz = (z0 + z1) * 0.5f;

							cosA = up.x * dirx + up.y * diry + up.z * dirz;

							if (fabs(-(cosA + 1)) < vml::math::EPSILON)
							{

								//	vml::os::Trace("%f\n", cosA);

									// Special case where 'from' is directly opposite to 'to'. In
									// other words, the angle between Vector 'from' and Vector 'to'
									// is 180 degrees. In this case, the following matrix is used:
									//
									// Let:
									//   F = from
									//   S = vector perpendicular to F
									//   U = S X F
									//
									// We want to rotate from (F, U, S) to (-F, U, -S)
									//
									// | -FxFx+UxUx-SxSx  -FxFy+UxUy-SxSy  -FxFz+UxUz-SxSz  0 |
									// | -FxFy+UxUy-SxSy  -FyFy+UyUy-SySy  -FyFz+UyUz-SySz  0 |
									// | -FxFz+UxUz-SxSz  -FyFz+UyUz-SySz  -FzFz+UzUz-SzSz  0 |
									// |       0                 0                0         1 |

								side.x = 0;
								side.y = up.z;
								side.z = -up.y;

								denum = side.x * side.x + side.y * side.y + side.z * side.z;

//								if (fabs(denum) < std::numeric_limits<float>::epsilon())
								if (fabs(denum) < vml::math::EPSILON)
								{
									side.x = -up.z;
									side.y = 0;
									side.z = up.x;
								}

								if (denum > -vml::math::EPSILON && denum < vml::math::EPSILON)
									denum = 1.0f / vml::math::EPSILON;

								denum = 1.0f / denum;

								side.x *= denum;
								side.y *= denum;
								side.z *= denum;

								// cross side and v1

								n.x = side.y*up.z - side.z*up.y;
								n.y = side.z*up.x - side.x*up.z;
								n.z = side.x*up.y - side.y*up.x;

								denum = n.x * n.x + n.y * n.y + n.z * n.z;

								if (denum > -vml::math::EPSILON && denum < vml::math::EPSILON)
									denum = 1.0f / vml::math::EPSILON;

								denum = 1.0f / denum;

								n.x *= denum;
								n.x *= denum;
								n.y *= denum;

								a11 = -(up.x * up.x) + (n.x * n.x) - (side.x * side.x);
								a12 = -(up.x * up.y) + (n.x * n.y) - (side.x * side.y);
								//				a13 = -(up.x * up.z) + (n.x * n.z) - (side.x * side.z);
								a21 = -(up.x * up.y) + (n.x * n.y) - (side.x * side.y);
								a22 = -(up.y * up.y) + (n.y * n.y) - (side.y * side.y);
								//				a23 = -(up.y * up.z) + (n.y * n.z) - (side.y * side.z);
								a31 = -(up.x * up.z) + (n.x * n.z) - (side.x * side.z);
								a32 = -(up.y * up.z) + (n.y * n.z) - (side.y * side.z);
								//				a33 = -(up.z * up.z) + (n.z * n.z) - (side.z * side.z);

							}
							else
							{

								// cross v1 and v2

								axis.x = up.y*dirz - up.z*diry;
								axis.y = up.z*dirx - up.x*dirz;
								axis.z = up.x*diry - up.y*dirx;

								k = 1.0f / (1.0f + cosA);

								a11 = (axis.x * axis.x * k) + cosA;
								a12 = (axis.y * axis.x * k) - axis.z;
								//					a13 = (axis.z * axis.x * k) + axis.y;
								a21 = (axis.x * axis.y * k) + axis.z;
								a22 = (axis.y * axis.y * k) + cosA;
								//					a23 = (axis.z * axis.y * k) - axis.x;
								a31 = (axis.x * axis.z * k) - axis.y;
								a32 = (axis.y * axis.z * k) + axis.x;
								//					a33=  (axis.z * axis.z * k) + cosA;

							}

							sx = 0.1f * SOAParticles.LifeSpan[i];
							sy = se * 0.5f;

							if (sx < 0.1f) sx = 0.1f;

							//				sy = 0.1f;

									//      first version
									//
									//		glm::vec3 a(-sx, -sy, 0);
									//		glm::vec3 b( sx, -sy, 0);
									//		glm::vec3 c( sx,  sy, 0);
									//		glm::vec3 d(-sx,  sy, 0);

									//		ra.x = a.x*a11 + a.y*a12 + a.z*a13 + cx;
									//		ra.y = a.x*a21 + a.y*a22 + a.z*a23 + cy;
									//		ra.z = a.x*a31 + a.y*a32 + a.z*a33 + cz;

									//		rb.x = b.x*a11 + b.y*a12 + b.z*a13 + cx;
									//		rb.y = b.x*a21 + b.y*a22 + b.z*a23 + cy;
									//		rb.z = b.x*a31 + b.y*a32 + b.z*a33 + cz;

									//		rc.x = c.x*a11 + c.y*a12 + c.z*a13 + cx;
									//		rc.y = c.x*a21 + c.y*a22 + c.z*a23 + cy;
									//		rc.z = c.x*a31 + c.y*a32 + c.z*a33 + cz;

									//		rd.x = d.x*a11 + d.y*a12 + d.z*a13 + cx;
									//		rd.y = d.x*a21 + d.y*a22 + d.z*a23 + cy;
									//		rd.z = d.x*a31 + d.y*a32 + d.z*a33 + cz;

									//		vml::DebugRender.DrawLine(ra, rb, vml::colors::Red, vml::colors::Red, view, false);
									//		vml::DebugRender.DrawLine(rb, rc, vml::colors::Red, vml::colors::Red, view, false);
									//		vml::DebugRender.DrawLine(rc, rd, vml::colors::Red, vml::colors::Red, view, false);
									//		vml::DebugRender.DrawLine(rd, ra, vml::colors::Red, vml::colors::Red, view, false);

									//		vml::DebugRender.DrawPoint(ra, vml::colors::Red, view);
									//		vml::DebugRender.DrawPoint(rb, vml::colors::Green, view);
									//		vml::DebugRender.DrawPoint(rc, vml::colors::Blue, view);
									//		vml::DebugRender.DrawPoint(rd, vml::colors::Yellow, view);

									// formula :  ( i * number of points + point position ) * components

									// first triangle

							offset = i * 6;

							k0 = sx * a11;
							k1 = sy * a12;
							q0 = sx * a21;
							q1 = sy * a22;
							w0 = sx * a31;
							w1 = sy * a32;

							a0 = k0 + k1;
							b0 = k0 - k1;
							c0 = q0 + q1;
							d0 = q0 - q1;
							e0 = w0 + w1;
							f0 = w0 - w1;

							// source 

				//				SOAParticles.Triangles[(offset    ) * 3    ] = -a0 + cx;
				//				SOAParticles.Triangles[(offset    ) * 3 + 1] = -c0 + cy;
				//				SOAParticles.Triangles[(offset    ) * 3 + 2] = -e0 + cz;
				//				SOAParticles.Triangles[(offset + 1) * 3    ] =  b0 + cx;
				//				SOAParticles.Triangles[(offset + 1) * 3 + 1] =  d0 + cy;
				//				SOAParticles.Triangles[(offset + 1) * 3 + 2] =  f0 + cz;
				//				SOAParticles.Triangles[(offset + 2) * 3    ] =  a0 + cx;
				//				SOAParticles.Triangles[(offset + 2) * 3 + 1] =  c0 + cy;
				//				SOAParticles.Triangles[(offset + 2) * 3 + 2] =  e0 + cz;

								// hard coded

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

							// first triangle

							SOAParticles.Triangles[offset1_0    ] = -a0 + cx;
							SOAParticles.Triangles[offset1_0 + 1] = -c0 + cy;
							SOAParticles.Triangles[offset1_0 + 2] = -e0 + cz;
							SOAParticles.Triangles[offset1_1    ] =  b0 + cx;
							SOAParticles.Triangles[offset1_1 + 1] =  d0 + cy;
							SOAParticles.Triangles[offset1_1 + 2] =  f0 + cz;
							SOAParticles.Triangles[offset1_2    ] =  a0 + cx;
							SOAParticles.Triangles[offset1_2 + 1] =  c0 + cy;
							SOAParticles.Triangles[offset1_2 + 2] =  e0 + cz;

							SOAParticles.UVs[offset2_0    ] = 1;
							SOAParticles.UVs[offset2_0 + 1] = 0;
							SOAParticles.UVs[offset2_1    ] = 1;
							SOAParticles.UVs[offset2_1 + 1] = 1;
							SOAParticles.UVs[offset2_2    ] = 0;
							SOAParticles.UVs[offset2_2 + 1] = 1;

							// second triangle

							SOAParticles.Triangles[offset1_3    ] =  SOAParticles.Triangles[offset1_0    ];
							SOAParticles.Triangles[offset1_3 + 1] =  SOAParticles.Triangles[offset1_0 + 1];
							SOAParticles.Triangles[offset1_3 + 2] =  SOAParticles.Triangles[offset1_0 + 2];
							SOAParticles.Triangles[offset1_4    ] =  SOAParticles.Triangles[offset1_2    ];
							SOAParticles.Triangles[offset1_4 + 1] =  SOAParticles.Triangles[offset1_2 + 1];
							SOAParticles.Triangles[offset1_4 + 2] =  SOAParticles.Triangles[offset1_2 + 2];
							SOAParticles.Triangles[offset1_5    ] = -b0 + cx;
							SOAParticles.Triangles[offset1_5 + 1] = -d0 + cy;
							SOAParticles.Triangles[offset1_5 + 2] = -f0 + cz;

							SOAParticles.UVs[offset2_3    ] = 1;
							SOAParticles.UVs[offset2_3 + 1] = 0;
							SOAParticles.UVs[offset2_4    ] = 0;
							SOAParticles.UVs[offset2_4 + 1] = 1;
							SOAParticles.UVs[offset2_5    ] = 0;
							SOAParticles.UVs[offset2_5 + 1] = 0;

						}

						//

						glBindVertexArray(VertexArrayID);
						
						// Buffer orphaning, a common way to improve streaming perf. 

						glBindBuffer(GL_ARRAY_BUFFER, VertexBufferObject);
						glBufferSubData(GL_ARRAY_BUFFER, 0, ParticlesCount * 6 * 3 * sizeof(GLfloat), &SOAParticles.Triangles[0]);

						// Buffer orphaning, a common way to improve streaming perf. 

						glBindBuffer(GL_ARRAY_BUFFER, UVBufferObject);
						glBufferSubData(GL_ARRAY_BUFFER, 0, ParticlesCount * 6 * 2 * sizeof(GLfloat), &SOAParticles.UVs[0]);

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
											  2,													    // size : r + g + b + a => 4
											  GL_FLOAT,													// type
											  GL_TRUE,												    // normalized?
											  0,													    // stride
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
						glEnable(GL_DEPTH_TEST);

						glBlendFunc(GL_SRC_ALPHA, GL_ONE);
						glDepthMask(GL_FALSE);
						glDrawArrays(GL_TRIANGLES, 0, ParticlesCount * 6);
						glDepthMask(GL_TRUE);

						glEnable(GL_CULL_FACE);
						glDisable(GL_BLEND);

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
					const glm::vec3 &GetPosition() const { return Position; }
					float GetSimulationTime() const { return SimulationTime; }

					// ---------------------------------------------------------------------------

					TexturedParticleEmitter(const TexturedParticleEmitter&) = delete;
					TexturedParticleEmitter& operator=(const TexturedParticleEmitter&) = delete;

					// ---------------------------------------------------------------------------
					// ctor / dtor

					TexturedParticleEmitter()
					{
						SimulationTime	 = 0;
						ParticlesCount	 = 0;
						AvailablesCount  = 0;
						BoundingBoxMin	 = glm::vec3(0, 0, 0);
						BoundingBoxMax	 = glm::vec3(0, 0, 0);
						FrustumCulling	 = true;
						DeltaTime		 = 0.001f;;
						ResourceFileName = "";

						VertexArrayID      = 0;
						VertexBufferObject = 0;
						UVBufferObject     = 0;
						ShaderProgram      = 0;
						Shader			   = nullptr;
						Texture			   = nullptr;

						ViewMatrixLocation				  = 0;		// view matrix shader location 
						ProjectionMatrixLocation		  = 0;		// projection matrix shader location
						ModelMatrixLocation				  = 0;
						NormalMatrixLocation			  = 0;
						ModelViewMatrixLocation			  = 0;
						ModelViewProjectionMatrixLocation = 0;
						Elongazion						  = 50;

					}

					~TexturedParticleEmitter()
					{
						if (VertexArrayID)	    { glDeleteVertexArrays(1, &VertexArrayID); VertexArrayID = 0; }
						if (VertexBufferObject) { glDeleteBuffers(1, &VertexBufferObject); VertexBufferObject = 0; }
						if (UVBufferObject)		{ glDeleteBuffers(1, &UVBufferObject); UVBufferObject = 0; }
						if (Texture) { vml::TextureStore->UnLoad(ResourceFileName); }
					}

			};
			
	}
}

