#pragma once

namespace vml
{
	namespace geo3d
	{
		namespace collisions
		{

			class AABBoxCollider
			{
				// ----------------------------------------------

				glm::vec3             Up;
				glm::vec3             Right;
				glm::vec3             Forward;
				glm::vec3             BoundingBoxCenter;
				glm::vec3             BoundingBoxMin;
				glm::vec3             BoundingBoxMax;
				vml::models::Model3d *AttachedModel;

			public:

				// ----------------------------------------------
				
				bool       Visible;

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

				const glm::vec3& GetBoundingBoxCenter() const
				{
					return BoundingBoxCenter;
				}

				// ----------------------------------------------

				void Transform()
				{
					BoundingBoxCenter   = AttachedModel->GetBoundingBoxCenter();
					Right				= AttachedModel->GetRightVector();
					Up					= AttachedModel->GetUpVector();
					Forward				= AttachedModel->GetForwardVector();
				}

				// ----------------------------------------------
				// ctor / dtor

				AABBoxCollider()
				{
					AttachedModel	  = nullptr;
					Visible			  = false;
					Right             = glm::vec3(1, 0, 1);
					Up                = glm::vec3(0, 1, 0);
					Forward           = glm::vec3(0, 0, 1);
					BoundingBoxCenter = glm::vec3(0, 0, 0);
					BoundingBoxMin	  = glm::vec3(0, 0, 0);
					BoundingBoxMax	  = glm::vec3(0, 0, 0);
				}

				AABBoxCollider(vml::models::Model3d *attachedmodel)
				{
					AttachedModel     = attachedmodel;
					Visible			  = false;
					BoundingBoxCenter = glm::vec3(0, 0, 0);
					BoundingBoxMin    = glm::vec3(0, 0, 0);
					BoundingBoxMax    = glm::vec3(0, 0, 0);
					Right             = glm::vec3(1, 0, 0);
					Up                = glm::vec3(0, 1, 0);
					Forward           = glm::vec3(0, 0, 1);
				}

				~AABBoxCollider()
				{
				}

			};

		}	//end of namespace collisions

	}	// end of geo3d namespace

}	// end of vml namespace
