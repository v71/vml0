#pragma once

////////////////////////////////////////////////////////////////////////

namespace vml
{
	namespace geo3d
	{
		namespace aoboxes
		{
			struct AOBBox
			{
				glm::vec3 BMin;
				glm::vec3 BMax;
			};
		}
	}
}

////////////////////////////////////////////////////////////////////////

namespace vml
{
	namespace geo3d
	{
		namespace aoboxes
		{
			namespace metrics
			{

				// ------------------------------------------------------------------
				// return boundng box edge in the form of a starting and ending vector

				void GetEdge(const glm::vec3 &bmin, const glm::vec3 &bmax, int edgeIndex, glm::vec3 &p, glm::vec3 &q)
				{
					switch (edgeIndex)
					{
						default:
							case  0: p = glm::vec3(bmin.x, bmin.y, bmin.z);	q = glm::vec3(bmin.x, bmin.y, bmax.z); return;
							case  1: p = glm::vec3(bmin.x, bmin.y, bmin.z);	q = glm::vec3(bmin.x, bmax.y, bmin.z); return;
							case  2: p = glm::vec3(bmin.x, bmin.y, bmin.z);	q = glm::vec3(bmax.x, bmin.y, bmin.z); return;
							case  3: p = glm::vec3(bmin.x, bmin.y, bmax.z);	q = glm::vec3(bmin.x, bmax.y, bmax.z); return;
							case  4: p = glm::vec3(bmin.x, bmin.y, bmax.z);	q = glm::vec3(bmax.x, bmin.y, bmax.z); return;
							case  5: p = glm::vec3(bmin.x, bmin.y, bmax.z);	q = glm::vec3(bmax.x, bmin.y, bmax.z); return;
							case  6: p = glm::vec3(bmin.x, bmax.y, bmin.z);	q = glm::vec3(bmax.x, bmax.y, bmin.z); return;
							case  7: p = glm::vec3(bmin.x, bmax.y, bmax.z);	q = glm::vec3(bmax.x, bmax.y, bmax.z); return;
							case  8: p = glm::vec3(bmax.x, bmin.y, bmin.z);	q = glm::vec3(bmax.x, bmin.y, bmax.z); return;
							case  9: p = glm::vec3(bmax.x, bmin.y, bmin.z);	q = glm::vec3(bmax.x, bmax.y, bmin.z); return;
							case 10: p = glm::vec3(bmax.x, bmin.y, bmax.z);	q = glm::vec3(bmax.x, bmax.y, bmax.z); return;
							case 11: p = glm::vec3(bmax.x, bmax.y, bmin.z); q = glm::vec3(bmax.x, bmax.y, bmax.z); return;
					}
				}


			}

		}	//end of namespace boxes

	}	// end of geo3d namespace

}	// end of vml namespace
