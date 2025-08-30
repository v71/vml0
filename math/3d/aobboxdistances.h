#pragma once

////////////////////////////////////////////////////////////////////////
// distance axis oriented bounding box  

namespace vml
{
	namespace geo3d
	{
		namespace distances
		{

			////////////////////////////////////////////////////////////////////////////////////
			// Given point p, return point q on (or in) OBB b, closest to p

			static void ClosestPointToOBB(const glm::vec3 &p,
										  const glm::vec3 &c, const glm::vec3 &right, const glm::vec3 &up, const glm::vec3 &fwd,
										  const glm::vec3 &halfextents,
										  glm::vec3 &q)
			{
				float dist;
				glm::vec3 d = p - c;

				// Start result at center of box; make steps from there

				q = c;

				// For each OBB axis...
				// ...project d onto that axis to get the distance
				// along the axis of d from the box center

				// x axis

				dist = glm::dot(d, right);

				// If distance farther than the box extents, clamp to the box

				if (dist > halfextents.x) dist = halfextents.x;
				if (dist < -halfextents.x) dist = -halfextents.x;

				// Step that distance along the axis to get world coordinate
				q += dist * right;

				// y axis

				dist = glm::dot(d, up);

				// If distance farther than the box extents, clamp to the box

				if (dist > halfextents.y) dist = halfextents.y;
				if (dist < -halfextents.y) dist = -halfextents.y;

				// Step that distance along the axis to get world coordinate
				q += dist * up;

				// z axis

				dist = glm::dot(d, fwd);

				// If distance farther than the box extents, clamp to the box

				if (dist > halfextents.z) dist = halfextents.z;
				if (dist < -halfextents.z) dist = -halfextents.z;

				// Step that distance along the axis to get world coordinate
				q += dist * fwd;

			}


		}	//end of namespace boxes

	}	// end of geo3d namespace

}	// end of vml namespace
