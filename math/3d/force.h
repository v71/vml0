#pragma once

namespace vml
{
	namespace math
	{
	
		/////////////////////////////////////////////////////////////////////
		// 3d force vector

		class Force
		{

			public:

				float	  Magnitude;
				glm::vec3 Direction;

				// -----------------------------------------------------
				// ctor / dtor

				Force()
				{
					Magnitude = 0.0f;
					Direction = glm::vec3(0, 0, 0);
				}

				Force(const float magnitude, const glm::vec3 &direction)
				{
					Magnitude = magnitude;
					Direction = direction;
				}

				~Force()
				{}

		};

		/////////////////////////////////////////////////////////////////////
		// 3d torque vector

		class Torque
		{

			public:

				glm::vec3 Force;
				glm::vec3 Direction;

				// -----------------------------------------------------
				// ctor / dtor

				Torque()
				{
					Force = glm::vec3(0, 0, 0);
					Direction = glm::vec3(0, 0, 0);
				}

				Torque(const glm::vec3 &force, const glm::vec3 &direction)
				{
					Force     = force;
					Direction = direction;
				}

				~Torque()
				{}

		};


	} // end of math namespace

} // end of vml namespace
