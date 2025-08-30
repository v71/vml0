#pragma once


//#include "stdafx.h"

namespace fa2040
{
	class Scientist
	{

		private:
			
			////////////////////////////////////////////////////////////////////////

			class AnimSequence
			{

				public:

					std::string							  Name;
					vml::models::Model3d				 *AttachedModel;
					int									  AnimFrameCount;
					int									  CurrentFrame;
					int									  StartFrame;
					int									  EndFrame;
					float								  DeltaTime;
					float								  DeltaTimeInc;
					bool								  TimerStarted;
					std::chrono::steady_clock::time_point StartingTime;
					std::chrono::steady_clock::time_point EndingTime;
		
					// --------------------------------------------------------------

					int Play2(float expirationtime)
					{
						if (!TimerStarted)
						{
							TimerStarted = true;
							StartingTime = std::chrono::steady_clock::now();
							//		vml::os::Trace("TimerStarted\n");
						}

						AttachedModel->SetMesh(CurrentFrame);

						DeltaTime += DeltaTimeInc;

						if (DeltaTime > 1)
						{
							DeltaTime = 0;

							CurrentFrame++;

							if (CurrentFrame > EndFrame)
							{
								CurrentFrame = EndFrame;

								EndingTime = std::chrono::steady_clock::now();

								float dt = (std::chrono::duration_cast<std::chrono::microseconds>(EndingTime - StartingTime).count()) / 1000000.0;

								//		vml::os::Trace("%f\n",dt);

								if (dt > expirationtime)
								{
									CurrentFrame = StartFrame;
									TimerStarted = false;
									DeltaTime = 0;
									//		vml::os::Trace("TimerEnded\n");

									return 1;
								}
							}
						}

						return 0;
					}


					// --------------------------------------------------------------

					void GetNextFrame()
					{
						CurrentFrame++;
						if (CurrentFrame > EndFrame)
							CurrentFrame = StartFrame;
						AttachedModel->SetMesh(CurrentFrame);
					}

					// --------------------------------------------------------------

					void GetPrevFrame()
					{
						CurrentFrame--;
						if (CurrentFrame <= StartFrame)
							CurrentFrame = StartFrame;
						AttachedModel->SetMesh(CurrentFrame);
					}

					// --------------------------------------------------------------

					void AddFrame(const std::string &filename)
					{
						AttachedModel->AddMultipleMesh(filename);
						AnimFrameCount++;
					}

					// --------------------------------------------------------------

					void Init()
					{
						DeltaTime = 0;
						CurrentFrame = StartFrame;
						TimerStarted = false;
						AttachedModel->SetMesh(CurrentFrame);
					}

					// --------------------------------------------------------------
					// ctor / dtor

					AnimSequence()
					{
						AnimFrameCount = 0;
						CurrentFrame = 0;
						StartFrame = 0;
						EndFrame = 0;
						DeltaTime = 0;
						DeltaTimeInc = 0.0125f *1.2f*2;
						TimerStarted = false;
						AttachedModel = nullptr;
						Name = "";
					}

					~AnimSequence()
					{}

			};
			
			// --------------------------------------------------------------

			void InitAnimSequence(const std::string &name)
			{
				Animations[AnimationsCount].Name = name;
				Animations[AnimationsCount].AnimFrameCount = 0;
				Animations[AnimationsCount].StartFrame = 0;
				Animations[AnimationsCount].CurrentFrame = 0;
				Animations[AnimationsCount].DeltaTime = 0;
				Animations[AnimationsCount].AttachedModel = RootModel;
			}

			// -------------------------------------------------------------------

			void AddFrame(const std::string &filename)
			{
				Animations[AnimationsCount].AttachedModel->AddMultipleMesh(filename);
				Animations[AnimationsCount].AnimFrameCount++;
			}

			// -------------------------------------------------------------------
			// seated to stand up animation sequence

			void LoadNeutral()
			{
				AnimationsCount = 0;

				Animations[0].Name = "Neutral";
				Animations[0].AnimFrameCount = 1;
				Animations[0].StartFrame = 0;
				Animations[0].EndFrame = 0;
				Animations[0].CurrentFrame = 0;
				Animations[0].DeltaTime = 0;
				Animations[0].AttachedModel = RootModel;

				AnimationsCount = 1;
			}

			// -------------------------------------------------------------------
			// seated to stand up animation sequence
			
			void LoadSeatedToStandupToNeutral()
			{
				InitAnimSequence("SeatedToNeutral");

				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000000.3df");
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000001.3df");
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000002.3df");
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000003.3df");
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000004.3df");
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000005.3df");
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000006.3df");
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000007.3df");
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000008.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000009.3df") );
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000010.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000011.3df") );
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000012.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000013.3df") );
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000014.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000015.3df") );
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000016.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000017.3df") );
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000018.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000019.3df") );
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000020.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000021.3df") );
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000022.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000023.3df") );
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000024.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000025.3df") );
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000026.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000027.3df") );
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000028.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000029.3df") );
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000030.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000031.3df") );
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000032.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000033.3df") );
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000034.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000035.3df") );
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000036.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000037.3df") );
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000038.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000039.3df") );
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000040.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000041.3df") );
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000042.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000043.3df") );
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000044.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000045.3df") );
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000046.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000047.3df") );
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000048.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000049.3df") );
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000050.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000051.3df") );
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000052.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000053.3df") );
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000054.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000055.3df") );
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000056.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000057.3df") );
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000058.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000059.3df") );
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000060.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000061.3df") );
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000062.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000063.3df") );
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000064.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000065.3df") );
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000066.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000067.3df") );
		//		AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000068.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000069.3df") );
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000070.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000071.3df") );
		//		AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000072.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000073.3df") );
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000074.3df") );
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000075.3df") );
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000076.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000077.3df") );
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000078.3df") );
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000079.3df") );
		//		AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000080.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000081.3df") );
					//			AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000082.3df") );
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000083.3df") );
						//		AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000084.3df") );
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000085.3df") );
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000086.3df") );
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000087.3df") );
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000088.3df") );
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000089.3df") );
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000090.3df") );
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000091.3df") );
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000092.3df") );
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000093.3df") );
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000094.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000095.3df") );
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000096.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000097.3df") );
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000098.3df") );
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000099.3df") );
			//	AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000100.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000101.3df") );
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000102.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000103.3df") );
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000104.3df") );

				AnimationsCount++;
			}

			// seated to stand up animation sequence

			void LoadNeutralToStandUpToSeated()
			{
				InitAnimSequence("NeutralToSeated");

				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000104.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000103.3df");
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000102.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000101.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000100.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000099.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000098.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000097.3df");
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000096.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000095.3df");
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000094.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000093.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000092.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000091.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000090.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000089.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000088.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000087.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000086.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000085.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000084.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000083.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000082.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000081.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000080.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000079.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000078.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000077.3df");
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000076.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000075.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000074.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000073.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000072.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000071.3df");
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000070.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000069.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000068.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000067.3df") );
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000066.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000065.3df") );
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000064.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000063.3df") );
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000062.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000061.3df") );
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000060.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000059.3df") );
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000058.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000057.3df") );
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000056.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000055.3df") );
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000054.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000053.3df") );
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000052.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000051.3df") );
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000050.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000049.3df") );
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000048.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000047.3df") );
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000046.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000045.3df") );
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000044.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000043.3df") );
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000042.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000041.3df") );
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000040.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000039.3df") );
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000038.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000037.3df") );
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000036.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000035.3df") );
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000034.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000033.3df") );
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000032.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000031.3df") );
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000030.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000029.3df") );
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000028.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000027.3df") );
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000026.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000025.3df") );
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000024.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000023.3df") );
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000022.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000021.3df") );
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000020.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000019.3df") );
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000018.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000017.3df") );
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000016.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000015.3df") );
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000014.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000013.3df") );
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000012.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000011.3df") );
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000010.3df");
				//				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000009.3df") );
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000008.3df");
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000007.3df");
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000006.3df");
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000005.3df");
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000004.3df");
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000003.3df");
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000002.3df");
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000001.3df");
				AddFrame("fa2040\\scientist2\\seated_standup_neutral\\seated_standup_neutral_000000.3df");

				AnimationsCount++;
			}

			// -------------------------------------------------------------------
			// neutral to look aroound animation sequence

			void LoadNeutralToLookAround()
			{
				InitAnimSequence("NeutralToLookAround");

				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000000.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000001.3df");
				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000002.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000003.3df");
				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000004.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000005.3df");
				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000006.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000007.3df");
				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000008.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000009.3df");
				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000010.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000011.3df");
				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000012.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000013.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000014.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000015.3df");
				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000016.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000017.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000018.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000019.3df");
				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000020.3df");

				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000021.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000022.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000023.3df");
				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000024.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000025.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000026.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000027.3df");
				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000028.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000029.3df");
				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000030.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000031.3df");
				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000032.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000033.3df");
				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000034.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000035.3df");
				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000036.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000037.3df");
				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000038.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000039.3df");
				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000040.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000041.3df");
				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000042.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000043.3df");
				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000044.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000045.3df");
				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000046.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000047.3df");
				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000048.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000049.3df");
				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000050.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000051.3df");
				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000052.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000053.3df");
				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000054.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000055.3df");
				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000056.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000057.3df");
				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000058.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000059.3df");
				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000060.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000061.3df");
				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000062.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000063.3df");
				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000064.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000065.3df");
				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000066.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000067.3df");
				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000068.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000069.3df");
				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000070.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000071.3df");
				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000072.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000073.3df");
				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000074.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000075.3df");
				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000076.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000077.3df");
				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000078.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000079.3df");
				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000080.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000081.3df");
				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000082.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000083.3df");
				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000084.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000085.3df");
				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000086.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000087.3df");
				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000088.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000089.3df");
				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000090.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000091.3df");
				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000092.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000093.3df");
				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000094.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000095.3df");
				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000096.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000097.3df");
				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000098.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000099.3df");
				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000100.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000101.3df");
				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000102.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000103.3df");
				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000104.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000105.3df");
				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000106.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000107.3df");
				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000108.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000109.3df");
				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000110.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000111.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000112.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000113.3df");
				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000114.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000115.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000116.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000117.3df");
				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000118.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000119.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000120.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000121.3df");
				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000122.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000123.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000124.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000125.3df");
				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000126.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000127.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000128.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000129.3df");
				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000130.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000131.3df");
				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000132.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000133.3df");
				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000134.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000135.3df");
				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000136.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000137.3df");
				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000138.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000139.3df");
				//				AddFrame("fa2040\\scientist2\\neutral_lookaraound\\neutral_lookaraound_000140.3df");

				AnimationsCount++;

			}

			// -------------------------------------------------------------------
			// neutral to wave animation sequence

			void LoadNeutralToWave()
			{
				InitAnimSequence("NeutralToWave");

				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000000.3df");
				//			AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000001.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000002.3df");
				//			AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000003.3df");
				//			AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000004.3df");
				//			AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000005.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000006.3df");
				//			AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000007.3df");
				//			AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000008.3df");
				//			AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000009.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000010.3df");
				//			AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000011.3df");
				//			AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000012.3df");
				//			AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000013.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000014.3df");
				//			AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000015.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000016.3df");
				//			AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000017.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000018.3df");
				//			AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000019.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000020.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000021.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000022.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000023.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000024.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000025.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000026.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000027.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000028.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000029.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000030.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000031.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000032.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000033.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000034.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000035.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000036.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000037.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000038.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000039.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000040.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000041.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000042.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000043.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000044.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000045.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000046.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000047.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000048.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000049.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000050.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000051.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000052.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000053.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000054.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000055.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000056.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000057.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000058.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000059.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000060.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000061.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000062.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000063.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000064.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000065.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000066.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000067.3df");
				//			AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000068.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000069.3df");
				//			AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000070.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000071.3df");
				//			AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000072.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000073.3df");
				//			AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000074.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000075.3df");
				//			AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000076.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000077.3df");
				//			AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000078.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000079.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000080.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000081.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000082.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000083.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000084.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000085.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000086.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000087.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000088.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000089.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000090.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000091.3df");
				//			AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000092.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000093.3df");
				//			AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000094.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000095.3df");
				//			AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000096.3df");
				//			AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000097.3df");
				//			AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000098.3df");
				AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000099.3df");
				//			AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000100.3df");
				//			AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000101.3df");
				//			AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000102.3df");
		//		AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000103.3df");
				//			AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000104.3df");
		//		AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000105.3df");
				//			AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000106.3df");
		//		AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000107.3df");
				//			AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000108.3df");
		//		AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000109.3df");
				//			AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000110.3df");
		//		AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000111.3df");
				//			AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000112.3df");
		//		AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000113.3df");
				//			AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000114.3df");
				//			AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000115.3df");
				//			AddFrame("fa2040\\scientist2\\neutral_waving\\neutral_waving_000116.3df");

				AnimationsCount++;

			}

			// -------------------------------------------------------------------
			// neutral to run animation sequence

			void LoadNeutralToRun()
			{
				InitAnimSequence("NeutralToRun");

				AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000000.3df");
				AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000001.3df");
				AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000002.3df");
				AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000003.3df");
				AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000004.3df");
				AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000005.3df");
				AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000006.3df");
				AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000007.3df");
				AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000008.3df");
				AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000009.3df");
				AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000010.3df");

				AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000011.3df");
				AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000012.3df");
				AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000013.3df");
				AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000014.3df");
				AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000015.3df");
				AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000016.3df");
				AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000017.3df");
				AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000018.3df");
				AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000019.3df");
				AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000020.3df");

				AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000021.3df");
				AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000022.3df");
				AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000023.3df");
				AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000024.3df");
				AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000025.3df");

			//	AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000026.3df");
			//	AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000027.3df");
			//	AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000028.3df");
			//	AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000029.3df");
			//	AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000030.3df");
			//	AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000031.3df");

			//	AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000032.3df");
			//	AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000033.3df");
			//	AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000034.3df");
			//	AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000035.3df");
			//	AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000036.3df");
			//	AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000037.3df");
			//	AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000038.3df");
			//	AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000039.3df");
			//	AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000040.3df");
			//	AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000041.3df");
			//	AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000042.3df");

				AnimationsCount++;

			}

			void LoadRunning()
			{
				InitAnimSequence("Run");

				//	AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000000.3df");
				//	AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000001.3df");
				//	AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000002.3df");
				//	AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000003.3df");
				//	AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000004.3df");
				AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000005.3df");
				AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000006.3df");
				AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000007.3df");
				AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000008.3df");
				AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000009.3df");
				AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000010.3df");
				AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000011.3df");
				AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000012.3df");
				AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000013.3df");
				AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000014.3df");
				AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000015.3df");
				AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000016.3df");
				AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000017.3df");
				AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000018.3df");
				AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000019.3df");
				AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000020.3df");
				AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000021.3df");
				AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000022.3df");
				AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000023.3df");
				AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000024.3df");
				AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000025.3df");
				//	AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000026.3df");
				//	AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000027.3df");
				//	AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000028.3df");
				//	AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000029.3df");
				//	AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000030.3df");
				//	AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000031.3df");

				AnimationsCount++;

			}

			// -------------------------------------------------------------------
			// neutral to run animation sequence

			void LoadRunToNeutral()
			{
				InitAnimSequence("RunToNEutral");

				AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000026.3df");
				AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000027.3df");
				AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000028.3df");
				AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000029.3df");
				AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000030.3df");
				AddFrame("fa2040\\scientist2\\neutral_run\\neutral_run_000031.3df");

				AnimationsCount++;

			}
			
		public:

			// --------------------------------------------------------------
			// animation frames
			
			static const unsigned int NEUTRAL                = 0;
			static const unsigned int SEATED_TO_NEUTRAL      = 1;
			static const unsigned int NEUTRAL_TO_LOOK_AROUND = 2;
			static const unsigned int NEUTRAL_TO_WAVE        = 3;
			static const unsigned int NEUTRAL_TO_SEATED		 = 4;
			static const unsigned int NEUTRAL_TO_RUN		 = 5;
			static const unsigned int RUNNING				 = 6;
			static const unsigned int RUNNING_TO_STOP		 = 7;

			// --------------------------------------------------------------
			// sceintsit state 

			static const unsigned int	ONPAD				 = 0;
			static const unsigned int	ONCOPTER			 = 1;
			static const unsigned int	GETTINGDOWN			 = 2;
			static const unsigned int	ONBAY				 = 3;
			static const unsigned int	SAVED				 = 4;

			// --------------------------------------------------------------

			vml::objects::Object3d	   *Object;
			vml::models::Model3d	   *RootModel;
			AnimSequence				Animations[16];
			int							AnimationsCount;
			int							TotalAnimationFrames;
			float						PosY;
			int 						AnimState;
			int							PushedAnimState;
			float						Angle;
			glm::vec3					Dir;
			glm::vec3					Pos;
			float					    Size;
			float						Speed;
			float						Radius;
			bool						TheChosen;
			int							Boarded;
			float						DeployTiming;
			bool						Dead;

			// -------------------------------------------------------------------
			// Object creation

			void CreateObject(const std::string &gameprojectdir,const std::string &name)
			{
				
				Object = new vml::objects::Object3d(name);

				int rendermode = vml::models::Model3d::RENDER_SOLID;
				int lighttype = vml::shaders::GlShaderProgram::PBR_POINT_LIGHT;

				//		rendermode = vml::models::Model3d::RENDER_WIRE;

				RootModel = Object->AddModel("body",
											"fa2040\\scientist2\\neutral\\neutral.3df",
											glm::vec3(0, 0, 0),
											glm::vec3(0, 0, 0),
											glm::vec3(1, 1, 1),
											rendermode,
											lighttype);

				AnimationsCount = 0;

				LoadNeutral();
				LoadSeatedToStandupToNeutral();
				LoadNeutralToLookAround();
				LoadNeutralToWave();
				LoadNeutralToStandUpToSeated();
				LoadNeutralToRun();
				LoadRunning();
				LoadRunToNeutral();

				Animations[NEUTRAL].StartFrame				  = 0;													Animations[NEUTRAL].EndFrame                = 0;
				Animations[SEATED_TO_NEUTRAL].StartFrame	  = Animations[NEUTRAL].EndFrame + 1;					Animations[SEATED_TO_NEUTRAL].EndFrame      = 43;
				Animations[NEUTRAL_TO_LOOK_AROUND].StartFrame = Animations[SEATED_TO_NEUTRAL].EndFrame + 1;			Animations[NEUTRAL_TO_LOOK_AROUND].EndFrame = 104;
				Animations[NEUTRAL_TO_WAVE].StartFrame        = Animations[NEUTRAL_TO_LOOK_AROUND].EndFrame + 1;	Animations[NEUTRAL_TO_WAVE].EndFrame		= 180;
				Animations[NEUTRAL_TO_SEATED].StartFrame	  = Animations[NEUTRAL_TO_WAVE].EndFrame + 1;			Animations[NEUTRAL_TO_SEATED].EndFrame		= 223;
				Animations[NEUTRAL_TO_RUN].StartFrame		  = Animations[NEUTRAL_TO_SEATED].EndFrame + 1;			Animations[NEUTRAL_TO_RUN].EndFrame			= 249;
				Animations[RUNNING].StartFrame				  = Animations[NEUTRAL_TO_RUN].EndFrame + 1;			Animations[RUNNING].EndFrame				= 270;
				Animations[RUNNING_TO_STOP].StartFrame		  = Animations[RUNNING].EndFrame + 1;					Animations[RUNNING_TO_STOP].EndFrame		= 276;

				// reset all animations

				for (size_t i = 0; i < AnimationsCount; ++i)
					Animations[i].Init();

				// compute total number of frames

				TotalAnimationFrames = 0;
				for (size_t i = 0; i < AnimationsCount; ++i)
					TotalAnimationFrames += Animations[i].AnimFrameCount;

				// start with neutral animation

				Animations[NEUTRAL].Init();

				// finalize object

				Object->Finalize(glm::vec3(0, 0, 0), glm::vec3(0, 0, 0), glm::vec3(Size, Size, Size));

				//	Object->SetAABoundingBoxToTrue();
				//  Object->SetBoundingSphereToTrue();
				vml::ObjectManager->Add(Object);

				Object->DropToFloor(PosY);
				
			}
			// --------------------------------------------------------------

			void ResetAnimations()
			{
				for (size_t i = 0; i < AnimationsCount; ++i)
					Animations[i].Init();
			}

			// --------------------------------------------------------------

			float GetRadius() const 
			{
				return Radius;
			}

			// --------------------------------------------------------------
			// ctor / dtor

			Scientist()
			{
				Object				 = nullptr;
				RootModel			 = nullptr;
				AnimationsCount		 = 0;
				TotalAnimationFrames = 0;
				AnimState			 = 0;
				PushedAnimState		 = 0;
				PosY				 = 0.0f;
				Angle				 = 0.0f;
				Size				 = 6;
				Dir					 = glm::vec3(0, 0, 0);
				Pos					 = glm::vec3(0, 0, 0);
				Speed				 = 0.008f;
				Radius				 = 4.0f;
				TheChosen			 = false;
				Boarded				 = ONPAD;
				DeployTiming		 = 0.0f;
				Dead				 = false;
			}

			~Scientist()
			{
			}

	};
}

///////////////////////////////////////////////////////////////////////////////////////
// this is the stack used for deploying scientist

namespace fa2040
{


	class ScientistStack
	{
			static const unsigned int SIZE = 8;		// maximum of 8 scientist at time

			fa2040::Scientist *Scientists[SIZE];
			int				   Top;

		public:

			// Utility function to add an element `x` to the stack

			bool Push(fa2040::Scientist *x)
			{
				if (Top==SIZE)
					return false;
				Scientists[Top++] = x;
				return true;
			}

			bool Pop()
			{
				if (Top<0) return false;
				Top--;
				return true;
			}

			// Utility function to check if the stack is empty or not

			bool IsEmpty()
			{
				return Top == 0;
			}

			// Utility function to return the size of the stack

			int Size()
			{
				return Top;
			}

			// Utility function to check if the stack is full or not

			bool IsFull()
			{
				return Top == SIZE;    
			}

			fa2040::Scientist *operator[](unsigned int i)
			{
				return Scientists[i];
			}

			// -----------------------------------------------------------------

			void Clean()
			{
				Top = 0;
				for (size_t i = 0; i < SIZE; ++i)
					Scientists[i] = nullptr;
			}
			
			// -----------------------------------------------------------------
			// Constructor to initialize the stack

			ScientistStack()
			{
				Top = 0;
				for (size_t i = 0; i < SIZE; ++i)
					Scientists[i] = nullptr;
			}

			// -----------------------------------------------------------------
			// Destructor to free memory allocated to the stack

			~ScientistStack()
			{
			}

	};

}
