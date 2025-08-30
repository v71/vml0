#pragma once

namespace vml
{
	namespace geo3d
	{
		namespace collisions
		{

			class EllipsoidCollider
			{
				// ----------------------------------------------

				glm::vec3             Up;
				glm::vec3             Right;
				glm::vec3             Forward;
				glm::vec3             Position;
				glm::vec3             Radii;
				vml::models::Model3d *AttachedModel;

			public:

				// ----------------------------------------------
				
				bool       Visible;
				glm::vec3  RelativePosition;
				glm::mat4  Matrix;

				// ----------------------------------------------
				
				vml::models::Model3d *GetAttachedModel() const
				{
					return AttachedModel;
				}

				// ----------------------------------------------

				void AttachToModel(vml::models::Model3d *model)
				{
					AttachedModel = model;
				}

				const glm::vec3 &GetForwardVector() const
				{
					return Forward;
				}

				const glm::vec3 &GetRightVector() const
				{
					return Right;
				}

				const glm::vec3 &GetUpVector() const
				{
					return Up;
				}

				const glm::vec3 &GetPosition() const
				{
					return Position;
				}

				const glm::vec3 &GetRadii() const
				{
					return Radii;
				}

				// ----------------------------------------------

				void Transform()
				{
					float *sourcematrix = AttachedModel->GetMptr();
					float *destmatrix   = glm::value_ptr(Matrix);
					glm::vec3 scaling   = AttachedModel->GetScaling();
					float scx           = Radii.x / scaling.x;
					float scy			= Radii.y / scaling.y;
					float scz			= Radii.z / scaling.z;

					destmatrix[ 0] = sourcematrix[ 0] * scx;
					destmatrix[ 1] = sourcematrix[ 1] * scx;
					destmatrix[ 2] = sourcematrix[ 2] * scx;
					destmatrix[ 3] = sourcematrix[ 3] * scx;
					destmatrix[ 4] = sourcematrix[ 4] * scy;
					destmatrix[ 5] = sourcematrix[ 5] * scy;
					destmatrix[ 6] = sourcematrix[ 6] * scy;
					destmatrix[ 7] = sourcematrix[ 7] * scy;
					destmatrix[ 8] = sourcematrix[ 8] * scz;
					destmatrix[ 9] = sourcematrix[ 9] * scz;
					destmatrix[10] = sourcematrix[10] * scz;
					destmatrix[11] = sourcematrix[11] * scz;
					destmatrix[12] = sourcematrix[0] * RelativePosition.x + sourcematrix[4] * RelativePosition.y + sourcematrix[ 8] * RelativePosition.z + sourcematrix[12];
					destmatrix[13] = sourcematrix[1] * RelativePosition.x + sourcematrix[5] * RelativePosition.y + sourcematrix[ 9] * RelativePosition.z + sourcematrix[13];
					destmatrix[14] = sourcematrix[2] * RelativePosition.x + sourcematrix[6] * RelativePosition.y + sourcematrix[10] * RelativePosition.z + sourcematrix[14];
					destmatrix[15] = sourcematrix[3] * RelativePosition.x + sourcematrix[7] * RelativePosition.y + sourcematrix[11] * RelativePosition.z + sourcematrix[15];

					Position.x = destmatrix[12];
					Position.y = destmatrix[13];
					Position.z = destmatrix[14];

					float denum;
					
					Right.x = destmatrix[0];
					Right.y = destmatrix[1];
					Right.z = destmatrix[2];
					denum = 1.0f / sqrtf(Right.x * Right.x + Right.y * Right.y + Right.z * Right.z);
					Right.x *= denum;
					Right.y *= denum;
					Right.z *= denum;

					Up.x = destmatrix[4];
					Up.y = destmatrix[5];
					Up.z = destmatrix[6];
					denum = 1.0f / sqrtf(Up.x * Up.x + Up.y * Up.y + Up.z * Up.z);
					Up.x *= denum;
					Up.y *= denum;
					Up.z *= denum;

					Forward.x = destmatrix[8];
					Forward.y = destmatrix[9];
					Forward.z = destmatrix[10];
					denum = 1.0f / sqrtf(Forward.x * Forward.x + Forward.y * Forward.y + Forward.z * Forward.z);
					Forward.x *= denum;
					Forward.y *= denum;
					Forward.z *= denum;
				}

				// ----------------------------------------------
				// ctor / dtor

				EllipsoidCollider()
				{
					AttachedModel	 = nullptr;
					Visible			 = false;
					Right            = glm::vec3(1, 0, 0);
					Up               = glm::vec3(0, 1, 0);
					Forward          = glm::vec3(0, 0, 1);
					Position         = glm::vec3(0, 0, 0);
					RelativePosition = glm::vec3(0, 0, 0);
					Radii			 = glm::vec3(1, 1, 1);

				}

				EllipsoidCollider(vml::models::Model3d *attachedmodel,const glm::vec3& relpos, const glm::vec3& radii)
				{
					AttachedModel    = attachedmodel;
					RelativePosition = relpos;
					Radii            = radii;
					Visible          = false;
					Right            = glm::vec3(1, 0, 1);
					Up               = glm::vec3(0, 1, 0);
					Forward          = glm::vec3(0, 0, 1);
					Position         = glm::vec3(0, 0, 0);

				}

				~EllipsoidCollider()
				{
				}

			};

		}	//end of namespace collisions

	}	// end of geo3d namespace

}	// end of vml namespace
