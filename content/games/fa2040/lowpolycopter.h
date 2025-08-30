#pragma once


namespace fa2040
{

	class LowPolyModel
	{

		public:

			glm::vec3  SourceTargetPosition[128];
			glm::vec3  TransformedTargetPosition[128];
			bool	   TargetRepaired[128];
			bool	   TargetVisited[128];
			glm::ivec3 Surfaces[128];
			glm::vec3  SurfaceNormal[128];
			int		   SurfacesCount;
			int		   TargetPositionCount;
			glm::vec3  Right, Up, Fwd;

			// ----------------------------------------------------------
			// Compute euler matrix

			void Transform(const float *matrix,const glm::vec3 &right, const glm::vec3 &up, const glm::vec3 &fwd)
			{
				for (size_t i = 0; i < TargetPositionCount; ++i)
				{
					TransformedTargetPosition[i].x = SourceTargetPosition[i].x*matrix[0] + SourceTargetPosition[i].y*matrix[4] + SourceTargetPosition[i].z*matrix[8] + matrix[12];
					TransformedTargetPosition[i].y = SourceTargetPosition[i].x*matrix[1] + SourceTargetPosition[i].y*matrix[5] + SourceTargetPosition[i].z*matrix[9] + matrix[13];
					TransformedTargetPosition[i].z = SourceTargetPosition[i].x*matrix[2] + SourceTargetPosition[i].y*matrix[6] + SourceTargetPosition[i].z*matrix[10] + matrix[14];
				}

				for (size_t i = 0; i < SurfacesCount; ++i)
				{
					int i0 = Surfaces[i].x;
					int i1 = Surfaces[i].y;
					int i2 = Surfaces[i].z;
					glm::vec3 p0 = TransformedTargetPosition[i0];
					glm::vec3 p1 = TransformedTargetPosition[i1];
					glm::vec3 p2 = TransformedTargetPosition[i2];
					glm::vec3 u = (p1 - p0);
					glm::vec3 v = (p2 - p0);
					SurfaceNormal[i] = glm::normalize(glm::cross(u, v));
				}

				// copy direction vectors

				Right = right;
				Up = up;
				Fwd = fwd;
			}

			// ----------------------------------------------------------

			void DrawSurface(int i, vml::views::View *view)
			{
				int i0 = Surfaces[i].x;
				int i1 = Surfaces[i].y;
				int i2 = Surfaces[i].z;
				glm::vec3 p0 = TransformedTargetPosition[i0];
				glm::vec3 n = SurfaceNormal[i];
				vml::DebugRender.DrawTriangle(view,TransformedTargetPosition[i0], TransformedTargetPosition[i1], TransformedTargetPosition[i2], vml::colors::Red);
				vml::DebugRender.DrawArrow(view,p0, p0 + n * 25.0f, vml::colors::White);
			}

			// ----------------------------------------------------------
			// init data 

			void Init()
			{
				//

				TargetPositionCount = 0;
				SourceTargetPosition[TargetPositionCount++] = glm::vec3(13.154200, -3.475790, 0.013775);
				SourceTargetPosition[TargetPositionCount++] = glm::vec3(8.803440, -1.477920, 0.023940);
				SourceTargetPosition[TargetPositionCount++] = glm::vec3(14.404500, 3.475790, 0.009787);
				SourceTargetPosition[TargetPositionCount++] = glm::vec3(2.958840, -2.737530, -1.481750);
				SourceTargetPosition[TargetPositionCount++] = glm::vec3(8.880360, -3.281020, -0.782900);
				SourceTargetPosition[TargetPositionCount++] = glm::vec3(8.897590, -2.957080, 0.652286);
				SourceTargetPosition[TargetPositionCount++] = glm::vec3(-13.131100, -0.400999, 0.142049);
				SourceTargetPosition[TargetPositionCount++] = glm::vec3(-14.404500, -2.066730, -0.775280);
				SourceTargetPosition[TargetPositionCount++] = glm::vec3(-6.057750, 0.047823, -1.027930);
				SourceTargetPosition[TargetPositionCount++] = glm::vec3(1.897220, -2.430350, 6.758640);
				SourceTargetPosition[TargetPositionCount++] = glm::vec3(0.999959, -1.638670, 0.743203);
				SourceTargetPosition[TargetPositionCount++] = glm::vec3(-6.745150, -1.224820, 1.842690);
				SourceTargetPosition[TargetPositionCount++] = glm::vec3(10.785300, -2.497890, -6.758640);
				SourceTargetPosition[TargetPositionCount++] = glm::vec3(-6.665440, 1.545800, 0.015577);
				SourceTargetPosition[TargetPositionCount++] = glm::vec3(10.871100, -2.430350, 6.758640);
				SourceTargetPosition[TargetPositionCount++] = glm::vec3(6.309630, -0.960081, 0.041723);
				SourceTargetPosition[TargetPositionCount++] = glm::vec3(-8.569760, -2.399220, 1.938140);
				SourceTargetPosition[TargetPositionCount++] = glm::vec3(2.979500, -2.532560, 1.463580);
				SourceTargetPosition[TargetPositionCount++] = glm::vec3(-3.815700, -0.334638, 2.084220);
				SourceTargetPosition[TargetPositionCount++] = glm::vec3(-6.076550, 0.146088, 1.188410);
				SourceTargetPosition[TargetPositionCount++] = glm::vec3(-14.398600, -2.069470, 0.991327);
				SourceTargetPosition[TargetPositionCount++] = glm::vec3(-12.277200, -1.079060, 1.260990);
				SourceTargetPosition[TargetPositionCount++] = glm::vec3(1.811490, -2.497890, -6.758640);
				SourceTargetPosition[TargetPositionCount++] = glm::vec3(-6.752140, -1.298880, -1.705210);
				SourceTargetPosition[TargetPositionCount++] = glm::vec3(1.000190, -1.835870, -0.715392);
				SourceTargetPosition[TargetPositionCount++] = glm::vec3(-8.514720, -2.442670, -1.793230);
				SourceTargetPosition[TargetPositionCount++] = glm::vec3(-3.814730, -0.440267, -1.963680);
				SourceTargetPosition[TargetPositionCount++] = glm::vec3(-12.274100, -1.097080, -1.049140);
				SourceTargetPosition[TargetPositionCount++] = glm::vec3(-8.000000, 3.000000, -16.000000);
				SourceTargetPosition[TargetPositionCount++] = glm::vec3(-8.000000, 3.000000, 16.000000);
				SourceTargetPosition[TargetPositionCount++] = glm::vec3(-24.000000, 3.000000, 0.000000);
				SourceTargetPosition[TargetPositionCount++] = glm::vec3(8.000000, 3.000000, 0.000000);

				//			vml::os::Trace("%d\n", TargetPositionCount);

				SurfacesCount = 0;
				Surfaces[SurfacesCount++] = glm::ivec3(0, 1, 2);
				Surfaces[SurfacesCount++] = glm::ivec3(2, 1, 0);
				Surfaces[SurfacesCount++] = glm::ivec3(0, 4, 1);
				Surfaces[SurfacesCount++] = glm::ivec3(9, 10, 11);
				Surfaces[SurfacesCount++] = glm::ivec3(12, 4, 0);
				Surfaces[SurfacesCount++] = glm::ivec3(5, 14, 0);
				Surfaces[SurfacesCount++] = glm::ivec3(16, 17, 18);
				Surfaces[SurfacesCount++] = glm::ivec3(19, 15, 13);
				Surfaces[SurfacesCount++] = glm::ivec3(17, 15, 18);
				Surfaces[SurfacesCount++] = glm::ivec3(5, 15, 17);
				Surfaces[SurfacesCount++] = glm::ivec3(1, 15, 5);
				Surfaces[SurfacesCount++] = glm::ivec3(18, 15, 19);
				Surfaces[SurfacesCount++] = glm::ivec3(16, 19, 21);
				Surfaces[SurfacesCount++] = glm::ivec3(6, 20, 21);
				Surfaces[SurfacesCount++] = glm::ivec3(16, 21, 20);
				Surfaces[SurfacesCount++] = glm::ivec3(13, 6, 21);
				Surfaces[SurfacesCount++] = glm::ivec3(13, 21, 19);
				Surfaces[SurfacesCount++] = glm::ivec3(19, 16, 18);
				Surfaces[SurfacesCount++] = glm::ivec3(1, 4, 15);
				Surfaces[SurfacesCount++] = glm::ivec3(26, 8, 15);
				Surfaces[SurfacesCount++] = glm::ivec3(25, 27, 8);
				Surfaces[SurfacesCount++] = glm::ivec3(25, 7, 27);
				Surfaces[SurfacesCount++] = glm::ivec3(8, 26, 25);
				Surfaces[SurfacesCount++] = glm::ivec3(6, 27, 7);
				Surfaces[SurfacesCount++] = glm::ivec3(13, 8, 27);
				Surfaces[SurfacesCount++] = glm::ivec3(25, 26, 3);
				Surfaces[SurfacesCount++] = glm::ivec3(6, 7, 20);
				Surfaces[SurfacesCount++] = glm::ivec3(22, 23, 24);
				Surfaces[SurfacesCount++] = glm::ivec3(3, 15, 4);
				Surfaces[SurfacesCount++] = glm::ivec3(0, 1, 5);
				Surfaces[SurfacesCount++] = glm::ivec3(3, 26, 15);
				Surfaces[SurfacesCount++] = glm::ivec3(13, 15, 8);
				Surfaces[SurfacesCount++] = glm::ivec3(6, 13, 27);
				Surfaces[SurfacesCount++] = glm::ivec3(28, 29, 30);
				Surfaces[SurfacesCount++] = glm::ivec3(28, 29, 31);
				Surfaces[SurfacesCount++] = glm::ivec3(30, 29, 28);
				Surfaces[SurfacesCount++] = glm::ivec3(31, 29, 28);

				// init flags

				ResetVisited();
				ResetRepaired();

			}

			// ----------------------------------------------------------

			void DrawWireModel(vml::views::View *view, bool drawpoints = true)
			{
				for (size_t i = 0; i < SurfacesCount; ++i)
				{
					vml::DebugRender.DrawWireTriangle(view,
													  TransformedTargetPosition[Surfaces[i].x],
													  TransformedTargetPosition[Surfaces[i].y],
													  TransformedTargetPosition[Surfaces[i].z],
													  vml::colors::Gray);
				}

				if (drawpoints)
				{
					for (size_t i = 0; i < TargetPositionCount; ++i)
					{
						vml::DebugRender.DrawPoint(view,TransformedTargetPosition[i], vml::colors::Red);
					}
				}
			}

			// ----------------------------------------------------------
			// reset

			void ResetRepaired()
			{
				for (size_t i = 0; i < TargetPositionCount; ++i)
					TargetRepaired[i] = 0;
			}

			void ResetVisited()
			{
				for (size_t i = 0; i < TargetPositionCount; ++i)
					TargetVisited[i] = 0;
			}

			bool AreAllPointsRepaired()
			{
				for (size_t i = 0; i < TargetPositionCount; ++i)
					if (!TargetRepaired[i]) return false;
				return true;
			}
			
			int AreAllPointsRepaired(float th)
			{
				int count = 0;
				for (size_t i = 0; i < TargetPositionCount; ++i)
					if (!TargetRepaired[i]) count++;
				int repaired = TargetPositionCount - count;
				float perc = (float)(repaired*100) / (float)TargetPositionCount;
				return perc>th;
			}
			
			// ----------------------------------------------------------
			// ctor / dtor

			LowPolyModel()
			{
				for (size_t i = 0; i < 128; ++i)
				{
					SourceTargetPosition[i] = glm::vec3(0, 0, 0);
					TransformedTargetPosition[i] = glm::vec3(0, 0, 0);
					Surfaces[i] = glm::ivec3(-1, -1, -1);
					SurfaceNormal[i] = glm::vec3(0, 0, 0);
					TargetRepaired[i] = 0;
					TargetVisited[i] = 0;
				}

				SurfacesCount = 0;
				TargetPositionCount = 0;
			}

			~LowPolyModel()
			{}

	};
}
