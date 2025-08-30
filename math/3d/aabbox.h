#pragma once

namespace vml
{
	namespace geo3d
	{

			////////////////////////////////////////////////////////////////////////////////////
			// axis aligned bounding box class

			class AABBox
			{

				private:

					glm::vec3 Min;
					glm::vec3 Max;
					glm::vec3 Center;
					glm::vec3 Extents;			
					glm::vec3 HalfExtents;

				public:

					// ------------------------------------------------------------------
					// getters

					const glm::vec3& GetMin()		  const { return Min; }
					const glm::vec3& GetMax()		  const { return Max; }
					const glm::vec3& GetCenter()	  const { return Center; }
					const glm::vec3& GetHalfExtents() const { return HalfExtents; }
					const glm::vec3& GetExtents()	  const { return Extents; }

					// ------------------------------------------------------------------
					// sets parameters for plane

					void Set(const glm::vec3 &bmin, const glm::vec3 &bmax)
					{
						Min           = bmin;
						Max           = bmax;
						Extents		  = Max - Min;
						Center        = (Max + Min) * 0.5f;
						HalfExtents	  = (Max - Min) * 0.5f;
					}

					// ------------------------------------------------------------------
					// ctor / dtor

					AABBox()
					{
						Set(glm::vec3(0, 0, 0),glm::vec3(0, 0, 0));
					}

					AABBox(const glm::vec3 &bmin, const glm::vec3 &bmax)
					{
						Set(bmin, bmax);
					}

					~AABBox()
					{}

			};

			////////////////////////////////////////////////////////////////////////////////////////
			// null aabbox 

			const vml::geo3d::AABBox NullAABBox = vml::geo3d::AABBox(glm::vec3(0, 0, 0), glm::vec3(0, 0, 0));

	}	// end of geo3d namespace

}	// end of vml namespace

