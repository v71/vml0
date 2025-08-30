#pragma once

namespace vml
{
	namespace geo3d
	{
		namespace distances
		{

			/////////////////////////////////////////////////////////////////////////////
			// Computes the distance between a point p and an AABB b

			static float SquaredClosestDistanceFromPointToAABB(const glm::vec3 &p, const glm::vec3 &bmin, const glm::vec3 &bmax)
			{
				float sqDist = 0.0f;
				float v;

				// For each axis count any excess distance outside box extents

				v = p.x;
				if (v < bmin.x) sqDist += (bmin.x - v) * (bmin.x - v);
				if (v > bmax.x) sqDist += (v - bmax.x) * (v - bmax.x);

				v = p.y;
				if (v < bmin.y) sqDist += (bmin.y - v) * (bmin.y - v);
				if (v > bmax.y) sqDist += (v - bmax.y) * (v - bmax.y);

				v = p.z;
				if (v < bmin.z) sqDist += (bmin.z - v) * (bmin.z - v);
				if (v > bmax.z) sqDist += (v - bmax.z) * (v - bmax.z);

				return sqDist;
			}

			/////////////////////////////////////////////////////////////////////////////
			// Given point p, return the point q on or in AABB b that is closest to p

			static void ClosestPointToAABB(const glm::vec3 &p, const glm::vec3 &bmin, const glm::vec3 &bmax, glm::vec3 &q)
			{
				// For each coordinate axis, if the point coordinate value is
				// outside box, clamp it to the box, else keep it as is

				float v;

				v = p.x;
				if (v < bmin.x) v = bmin.x;		// v = max(v, bmin.x)
				if (v > bmax.x) v = bmax.x;		// v = min(v, bmax.x)
				q.x = v;

				v = p.y;
				if (v < bmin.y) v = bmin.y;		// v = max(v, bmin.y)
				if (v > bmax.y) v = bmax.y;		// v = min(v, bmax.y)
				q.y = v;

				v = p.z;
				if (v < bmin.z) v = bmin.z;		// v = max(v, bmin.z)
				if (v > bmax.z) v = bmax.z;		// v = min(v, bmax.z)
				q.z = v;

			}

		}	// end of distances namespace

	}	// end of geo3d namespace

}	// end of vml namespace
