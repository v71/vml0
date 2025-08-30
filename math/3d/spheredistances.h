#pragma once

namespace vml
{
	namespace geo3d
	{
		namespace distances
		{

			/////////////////////////////////////////////////////////////////////////////////////////
			// Closest point on sphere to triabgle

			static glm::vec3 ClosestSpherePointToTriangle(const glm::vec3 &p, const glm::vec3 &a, const glm::vec3 &b, const glm::vec3 &c)
			{
				// Check if P in vertex region outside A

				glm::vec3 ab = b - a;
				glm::vec3 ac = c - a;
				glm::vec3 ap = p - a;

				float d1 = glm::dot(ab, ap);

				float d2 = glm::dot(ac, ap);

				// barycentric coordinates (1,0,0)

				if (d1 < 0.0f && d2 < 0.0f) return a;

				// Check if P in vertex region outside B

				glm::vec3 bp = p - b;

				float d3 = glm::dot(ab, bp);

				float d4 = glm::dot(ac, bp);

				// barycentric coordinates (0,1,0)

				if (d3 > 0.0f && d4 < d3) return b;

				// Check if P in edge region of AB, if so return projection of P onto AB

				float vc = d1 * d4 - d3 * d2;

				if (vc < 0.0f && d1 > 0.0f && d3 < 0.0f)
				{
					float v = d1 / (d1 - d3);

					// barycentric coordinates (1-v,v,0)

					return a + v * ab;
				}

				// Check if P in vertex region outside C

				glm::vec3 cp = p - c;

				float d5 = glm::dot(ab, cp);

				float d6 = glm::dot(ac, cp);

				// barycentric coordinates (0,0,1)

				if (d6 > 0.0f && d5 < d6) return c;

				// Check if P in edge region of AC, if so return projection of P onto AC

				float vb = d5 * d2 - d1 * d6;

				if (vb < 0.0f && d2 > 0.0f && d6 < 0.0f)
				{

					float w = d2 / (d2 - d6);

					// barycentric coordinates (1-w,0,w)

					return a + w * ac;
				}

				// Check if P in edge region of BC, if so return projection of P onto BC

				float va = d3 * d6 - d5 * d4;

				if (va < 0.0f && (d4 - d3) > 0.0f && (d5 - d6) > 0.0f)
				{
					float w = (d4 - d3) / ((d4 - d3) + (d5 - d6));

					// barycentric coordinates (0,1-w,w)

					return b + w * (c - b);
				}

				// P inside face region. Compute Q through its barycentric coordinates (u,v,w)

				float denom = 1.0f / (va + vb + vc);

				float v = vb * denom;

				float w = vc * denom;

				// = u*a + v*b + w*c, u = va * denom = 1.0f - v - w

				return a + ab * v + ac * w;
			}

		}	//end of namespace boxes

	}	// end of geo3d namespace

}	// end of vml namespace
