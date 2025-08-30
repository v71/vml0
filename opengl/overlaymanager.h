#pragma once


////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// array of effects overlay 
// overlay must be rendered afeter all opaque objects have been rendered possibily in a sorted fashion
// i am not considering sorting for themoment becasue all overlays will be rendered in the final stage

namespace vml
{
	namespace overlays
	{
		class OverlaysRender
		{
				// ---------------------------------------------------
				// release all overlays

				void ReleaseAll()
				{
					for (size_t i = 0; i < Overlays.size(); ++i)
						delete (Overlays[i]);
					Overlays.clear();
				}

			public:


				// ---------------------------------------------------
				
				void Init()
				{
					ReleaseAll();
				}

				// ---------------------------------------------------

				void Add(EffectOverlay *overlay)
				{
					Overlays.emplace_back(overlay);
				}

				// ---------------------------------------------------

				void Transform(vml::views::View *view)
				{
					for (size_t i = 0; i < Overlays.size(); ++i)
						Overlays[i]->Transform(view);

					
				}

				// ---------------------------------------------------

				void Draw(vml::views::View *view)
				{
					for (size_t i = 0; i < Overlays.size(); ++i)
					{
						if (Overlays[i]->Visible)
						{
							Overlays[i]->Draw(view);
						}
					}
				}

				// ---------------------------------------------------

				std::vector<EffectOverlay*> Overlays;

				// ---------------------------------------------------
				// ctor / dtor

				OverlaysRender()
				{}

				~OverlaysRender()
				{
					ReleaseAll();
				}


		};

	}

}


