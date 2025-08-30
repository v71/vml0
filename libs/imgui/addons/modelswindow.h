#pragma once

// -----------------------------------------------------------
//	

static void ShowCurrentModelPage(vml::objects::Object3d *object)
{
    /*
	int indentspace = 20;
	ImVec4 TextCol0 = ImVec4(1, 1, 0, 1);

	vml::models::Model3d *model = nullptr;

	if (object) model = object->GetCurrentModel();

	if (!object || !model)
	{
		ImGuiWindowFlags window_flags = ImGuiWindowFlags_HorizontalScrollbar;
		ImGui::BeginChild("Child1", ImVec2(-FLT_MIN, 0.0f), false, window_flags);
		int currentwidth = ImGui::GetWindowSize().x;
		int currentheight = ImGui::GetWindowSize().y;
		ImGui::SetCursorPosX((currentwidth - 130) / 2);
		ImGui::SetCursorPosY((currentheight) / 2);
		ImGui::TextColored(TextCol0, "NO MODEL SELECTED");
		ImGui::EndChild();
		return;
	}

	int modelid = object->GetModelId(model);
	char label[32] = { 0 };
	sprintf_s(label, "%d", modelid);

	std::string text = "Model #" + std::string(label) + " (" + model->GetScreenName() + ")";

	if (ImGui::CollapsingHeader(text.c_str()))
	{

		ImGuiWindowFlags window_flags = ImGuiWindowFlags_HorizontalScrollbar;

		ImGui::BeginChild("Child1", ImVec2(-FLT_MIN, 0.0f), false, window_flags);

		// model properties

		ImGui::AlignTextToFramePadding();
		ImGui::Indent(indentspace);

		if (ImGui::TreeNode("Properties"))
		{

			ImGui::Columns(2, "mycolumns");
			ImGui::Separator();
			ImGui::Text("Property"); ImGui::NextColumn();
			ImGui::Text("Value"); ImGui::NextColumn();
			ImGui::Separator();

			ImGui::Text("Asset Type");
			ImGui::NextColumn();
			ImGui::TextColored(TextCol0, "%s", model->GetObjectType().c_str());
			ImGui::NextColumn();
			ImGui::Text("ScreenName");
			ImGui::NextColumn();
			ImGui::TextColored(TextCol0, "%s", model->GetScreenName().c_str());
			ImGui::NextColumn();
			ImGui::Text("Full Path ScreenName");
			ImGui::NextColumn();
			ImGui::TextColored(TextCol0, "%s", model->GetFullPathScreenName().c_str());
			ImGui::NextColumn();
			ImGui::Text("Model Id");
			ImGui::NextColumn();
			ImGui::TextColored(TextCol0, "%d", modelid);

			if (model->GetParent())
			{
				ImGui::NextColumn();
				ImGui::Text("Parent ScreenName");
				ImGui::NextColumn();
				ImGui::TextColored(TextCol0, "%s", model->GetParent()->GetScreenName().c_str());
				ImGui::NextColumn();
				ImGui::Text("Parent Full Path ScreenName");
				ImGui::NextColumn();
				ImGui::TextColored(TextCol0, "%s", model->GetParent()->GetFullPathScreenName().c_str());
			}

			ImGui::NextColumn();
			ImGui::Text("Mesh");
			ImGui::NextColumn();
			ImGui::TextColored(TextCol0, "%s", model->GetMesh()->GetResourceFileName().c_str());

			ImGui::Separator();
			ImGui::Columns(1);
			ImGui::TreePop();
		}

		ImGui::Unindent(indentspace);

		// shader info

		ImGui::AlignTextToFramePadding();
		ImGui::Indent(indentspace);

		if (ImGui::TreeNode("Shader"))
		{
			ImGui::Columns(2, "mycolumns");
			ImGui::Separator();
			ImGui::Text("Type"); ImGui::NextColumn();
			ImGui::TextColored(TextCol0, "%s", model->GetShader()->GetTypeString().c_str());
			ImGui::NextColumn();
			ImGui::Separator();

			ImGui::Text("FileName"); ImGui::NextColumn();
			ImGui::TextColored(TextCol0, "%s", model->GetShader()->GetResourceFileName().c_str());

			ImGui::Separator();
			ImGui::Columns(1);

			ImGui::TreePop();
		}

		ImGui::Unindent(indentspace);

		// children

		ImGui::AlignTextToFramePadding();
		ImGui::Indent(indentspace);

		if (ImGui::TreeNode("Children"))
		{
			size_t n = model->GetChildCount();

			if (n > 0)
			{
				ImGui::Columns(2, "mycolumns");
				ImGui::Separator();
				ImGui::Text("Model#"); ImGui::NextColumn();
				ImGui::Text("ScreenName"); ImGui::NextColumn();
				ImGui::Separator();

				for (size_t i = 0; i < n; ++i)
				{
					char label[32] = { 0 };
					sprintf_s(label, "%d", (int)i);

					ImGui::Text(label);
					ImGui::NextColumn();
					ImGui::TextColored(TextCol0, "%s", model->GetChild(i)->GetScreenName().c_str());
					ImGui::NextColumn();

				}

				ImGui::Separator();
				ImGui::Columns(1);
			}
			else
			{
				ImGuiWindowFlags window_flags = ImGuiWindowFlags_HorizontalScrollbar;
				ImGui::BeginChild("Child2", ImVec2(-FLT_MIN, 30.0f), false, window_flags);
				int currentwidth = ImGui::GetWindowSize().x;
				int currentheight = ImGui::GetWindowSize().y;
				ImGui::SetCursorPosX((currentwidth - 180) / 2);
				ImGui::SetCursorPosY((currentheight - 20) / 2);
				ImGui::TextColored(TextCol0, "MODEL HAS NO CHILDREN");
				ImGui::EndChild();
			}

			ImGui::TreePop();

		}

		ImGui::Unindent(indentspace);

		// flags

		ImGui::AlignTextToFramePadding();
		ImGui::Indent(indentspace);

		if (ImGui::TreeNode("Internal Flags"))
		{

			bool  c1 = model->IsModelInFrusutm();
			bool  c2 = model->IsModelIntersectedByFrustum();
			bool  c3 = model->IsModelOutOfFrustum();
			bool  c4 = model->IsHovered();
			bool  c5 = model->IsSelected();
			bool  c6 = model->IsInvisible();
			bool  c7 = model->IsRenderModeWire();
			bool  c8 = model->IsRenderModeSolid();
			bool  c9 = model->IsAABoundingBoxVisible();
			bool c10 = model->IsAOBoundingBoxVisible();
			bool c11 = model->IsBoundingSphereVisible();
			bool c12 = model->IsRotationModeEuler();
			bool c13 = model->IsRotationModeQuaternions();
            bool c14 = model->IsRefSystemVisible();
			char label[32] = { 0 };
			sprintf_s(label, "%d", model->GetFlags());

			ImGui::Separator();
			ImGui::AlignTextToFramePadding();
			ImGui::Indent(indentspace);
			ImGui::TextColored(ImVec4(1, 1, 1, 1), "Flag Value : ");
			ImGui::SameLine();
			ImGui::TextColored(TextCol0, "%s", label);
			ImGui::Separator();
			ImGui::Checkbox("Frustum In", &c1);
			ImGui::Checkbox("Frustum Intersected", &c2);
			ImGui::Checkbox("Frustum Out", &c3);
			ImGui::Checkbox("Hovered", &c4);
			ImGui::Checkbox("Selected", &c5);
			ImGui::Checkbox("Invisible", &c6);
			ImGui::Checkbox("Render Mode Wire", &c7);
			ImGui::Checkbox("Render Mode Solid", &c8);
			ImGui::Checkbox("Draw Axis Aligned Bounding Box", &c9);
			ImGui::Checkbox("Draw Axis Oriented Bounding Box", &c10);
			ImGui::Checkbox("Draw Bounding Sphere", &c11);
            ImGui::Checkbox("Draw Reference System", &c14);
			ImGui::Checkbox("Euler Angles", &c12);
			ImGui::Checkbox("Quaternions", &c13);
			ImGui::Separator();
			ImGui::Unindent(indentspace);

			ImGui::TreePop();
		}

		ImGui::Unindent(indentspace);

		// Debug Drawing Flags

		ImGui::AlignTextToFramePadding();
		ImGui::Indent(indentspace);

		if (ImGui::TreeNode("Debug Drawing Flags"))
		{

			ImGui::Columns(3, "mycolumns");
			ImGui::Separator();
			ImGui::Text("Property"); ImGui::NextColumn();
			ImGui::Text("Value"); ImGui::NextColumn();
			ImGui::Text("Flag"); ImGui::NextColumn();
			ImGui::Separator();

			ImGui::TextColored(TextCol0, "Solid Render Mode");
			ImGui::NextColumn();
			static bool rendermode = 0;
			if (model->IsRenderModeSolid()) rendermode = 1;
			ToggleButton("RenderModeSolid :", &rendermode);
			if (rendermode == 0) { ImGui::NextColumn(); ImGui::TextColored(TextCol0, "Off"); model->SetDebugRenderWire(); ImGui::NextColumn(); }
			if (rendermode == 1) { ImGui::NextColumn(); ImGui::TextColored(TextCol0, "On"); model->SetDebugRenderSolid(); ImGui::NextColumn(); }

			ImGui::TextColored(TextCol0, "Axis Aligned Bounding Box");
			ImGui::NextColumn();
			static bool drawaaboundingbox = 0;
			if (model->IsAABoundingBoxVisible()) drawaaboundingbox = 1;
			ToggleButton("Draw0", &drawaaboundingbox);
			if (drawaaboundingbox == 0) { ImGui::NextColumn(); ImGui::TextColored(TextCol0, "Off"); model->SetAABoundingBoxToFalse(); ImGui::NextColumn(); }
			if (drawaaboundingbox == 1) { ImGui::NextColumn(); ImGui::TextColored(TextCol0, "On"); model->SetAABoundingBoxToTrue(); ImGui::NextColumn(); }

			ImGui::TextColored(TextCol0, "Axis Oriented Bounding Box");
			ImGui::NextColumn();
			static bool drawaoboundingbox = 0;
			if (model->IsAOBoundingBoxVisible()) drawaoboundingbox = 1;
			ToggleButton("Draw1", &drawaoboundingbox);
			if (drawaoboundingbox == 0) { ImGui::NextColumn(); ImGui::TextColored(TextCol0, "Off"); model->SetAOBoundingBoxToFalse(); ImGui::NextColumn(); }
			if (drawaoboundingbox == 1) { ImGui::NextColumn(); ImGui::TextColored(TextCol0, "On"); model->SetAOBoundingBoxToTrue(); ImGui::NextColumn(); }

			ImGui::TextColored(TextCol0, "Bounding Sphere");
			ImGui::NextColumn();
			static bool drawboundingsphere = 0;
			if (model->IsBoundingSphereVisible()) drawboundingsphere = 1;
			ToggleButton("Draw2", &drawboundingsphere);
			if (drawboundingsphere == 0) { ImGui::NextColumn(); ImGui::TextColored(TextCol0, "Off");  model->SetBoundingSphereToFalse(); ImGui::NextColumn(); }
			if (drawboundingsphere == 1) { ImGui::NextColumn(); ImGui::TextColored(TextCol0, "On"); model->SetBoundingSphereToTrue(); ImGui::NextColumn(); }


            ImGui::TextColored(TextCol0, "Reference System");
            ImGui::NextColumn();
            static bool drawrefsystem = 0;
            if (model->IsRefSystemVisible()) drawrefsystem = 1;
            ToggleButton("Draw3", &drawrefsystem);
            if (drawrefsystem == 0) { ImGui::NextColumn(); ImGui::TextColored(TextCol0, "Off");  model->SetRefSystemToFalse(); ImGui::NextColumn(); }
            if (drawrefsystem == 1) { ImGui::NextColumn(); ImGui::TextColored(TextCol0, "On"); model->SetRefSystemToTrue(); ImGui::NextColumn(); }

			ImGui::Separator();
			ImGui::Columns(1);

			ImGui::TreePop();
		}

		ImGui::Unindent(indentspace);

		// Geometry

		ImGui::AlignTextToFramePadding();
		ImGui::Indent(indentspace);

		if (ImGui::TreeNode("Geometry"))
		{

			ImGui::AlignTextToFramePadding();
			ImGui::Indent(indentspace);

			if (ImGui::TreeNode("Position"))
			{
				const glm::vec3 pos = model->GetPosition();
				const glm::ivec3 lockpos = model->GetLockPosition();
				static bool lockx = lockpos.x;

				ImGui::Columns(4, "mycolumns");
				ImGui::Separator();
				ImGui::Text("Components"); ImGui::NextColumn();
				ImGui::Text("X"); ImGui::NextColumn();
				ImGui::Text("Y"); ImGui::NextColumn();
				ImGui::Text("Z"); ImGui::NextColumn();
				ImGui::Separator();
				ImGui::Text("Position"); ImGui::NextColumn();
				ImGui::TextColored(TextCol0, "%f", pos.x);
				ImGui::NextColumn();
				ImGui::TextColored(TextCol0, "%f", pos.y); ImGui::NextColumn();
				ImGui::TextColored(TextCol0, "%f", pos.z); ImGui::NextColumn();
				ImGui::Separator();

				ImGui::Text("Locked"); ImGui::NextColumn();
				ImGui::TextColored(TextCol0, "%d", lockpos.y);
				ImGui::NextColumn();
				ImGui::TextColored(TextCol0, "%d", lockpos.y);
				ImGui::NextColumn();
				ImGui::TextColored(TextCol0, "%d", lockpos.z);

				ImGui::Columns(1);
				ImGui::Separator();

				ImGui::TreePop();
			}

			ImGui::Unindent(indentspace);

			ImGui::AlignTextToFramePadding();
			ImGui::Indent(indentspace);

			if (ImGui::TreeNode("Angles"))
			{
				const glm::vec3 angles = model->GetAngles();
				const glm::ivec3 lockangles = model->GetLockAngles();

				ImGui::Columns(4, "mycolumns");
				ImGui::Separator();
				ImGui::Text("Components"); ImGui::NextColumn();
				ImGui::Text("X"); ImGui::NextColumn();
				ImGui::Text("Y"); ImGui::NextColumn();
				ImGui::Text("Z"); ImGui::NextColumn();
				ImGui::Separator();
				ImGui::Text("Angles"); ImGui::NextColumn();
				ImGui::TextColored(TextCol0, "%f", vml::math::RADTODEG*angles.x);	ImGui::NextColumn();
				ImGui::TextColored(TextCol0, "%f", vml::math::RADTODEG*angles.y);	ImGui::NextColumn();
				ImGui::TextColored(TextCol0, "%f", vml::math::RADTODEG*angles.z);	ImGui::NextColumn();
				ImGui::Separator();
				ImGui::Text("Locked"); ImGui::NextColumn();
				ImGui::TextColored(TextCol0, "%d", lockangles.x);	ImGui::NextColumn();
				ImGui::TextColored(TextCol0, "%d", lockangles.y);	ImGui::NextColumn();
				ImGui::TextColored(TextCol0, "%d", lockangles.z);	ImGui::NextColumn();
				ImGui::Columns(1);
				ImGui::Separator();

				ImGui::TreePop();
			}

			ImGui::Unindent(indentspace);

			ImGui::AlignTextToFramePadding();
			ImGui::Indent(indentspace);

			if (ImGui::TreeNode("Scaling"))
			{
				const glm::vec3 scale = model->GetScaling();

				ImGui::Columns(4, "mycolumns");
				ImGui::Separator();
				ImGui::Text("Components"); ImGui::NextColumn();
				ImGui::Text("X"); ImGui::NextColumn();
				ImGui::Text("Y"); ImGui::NextColumn();
				ImGui::Text("Z"); ImGui::NextColumn();
				ImGui::Separator();
				ImGui::Text("Scale"); ImGui::NextColumn();
				ImGui::TextColored(TextCol0, "%f", scale.x);	ImGui::NextColumn();
				ImGui::TextColored(TextCol0, "%f", scale.y);	ImGui::NextColumn();
				ImGui::TextColored(TextCol0, "%f", scale.z);	ImGui::NextColumn();
				ImGui::Columns(1);
				ImGui::Separator();

				ImGui::TreePop();
			}

			ImGui::Unindent(indentspace);

			// radius 

			ImGui::AlignTextToFramePadding();
			ImGui::Indent(indentspace);

			if (ImGui::TreeNode("Radius"))
			{
				ImGui::Separator();
				ImGui::AlignTextToFramePadding();
				ImGui::Indent(indentspace);
				ImGui::TextColored(ImVec4(1, 1, 1, 1), "Value : "); ImGui::SameLine();
				ImGui::TextColored(TextCol0, "%f", model->GetRadius());
				ImGui::Separator();
				ImGui::Unindent(indentspace);
				ImGui::TreePop();
			}

			ImGui::Unindent(indentspace);

			// axis aligned bounding box

			ImGui::AlignTextToFramePadding();
			ImGui::Indent(indentspace);

			if (ImGui::TreeNode("Axis Aligned Bounding Box"))
			{

				const glm::vec3 *boundingbox = model->GetAlignedBoundingBox();
				const glm::vec3 &center = model->GetBoundingBoxCenter();
				const glm::vec3 &extents = model->GetBoundingBoxExtents();

				ImGui::Columns(4, "mycolumns");
				ImGui::Separator();
				ImGui::Text("Components"); ImGui::NextColumn();
				ImGui::Text("X"); ImGui::NextColumn();
				ImGui::Text("Y"); ImGui::NextColumn();
				ImGui::Text("Z"); ImGui::NextColumn();
				ImGui::Separator();
				ImGui::Text("Min"); ImGui::NextColumn();
				ImGui::TextColored(TextCol0, "%f", boundingbox[0].x); ImGui::NextColumn();
				ImGui::TextColored(TextCol0, "%f", boundingbox[0].y); ImGui::NextColumn();
				ImGui::TextColored(TextCol0, "%f", boundingbox[0].z); ImGui::NextColumn();
				ImGui::Text("Max"); ImGui::NextColumn();
				ImGui::TextColored(TextCol0, "%f", boundingbox[7].x); ImGui::NextColumn();
				ImGui::TextColored(TextCol0, "%f", boundingbox[7].y); ImGui::NextColumn();
				ImGui::TextColored(TextCol0, "%f", boundingbox[7].z); ImGui::NextColumn();
				ImGui::Text("Center"); ImGui::NextColumn();
				ImGui::TextColored(TextCol0, "%f", center.x); ImGui::NextColumn();
				ImGui::TextColored(TextCol0, "%f", center.y); ImGui::NextColumn();
				ImGui::TextColored(TextCol0, "%f", center.z); ImGui::NextColumn();
				ImGui::Text("Extents"); ImGui::NextColumn();
				ImGui::TextColored(TextCol0, "%f", extents.x); ImGui::NextColumn();
				ImGui::TextColored(TextCol0, "%f", extents.y); ImGui::NextColumn();
				ImGui::TextColored(TextCol0, "%f", extents.z); ImGui::NextColumn();
				ImGui::Columns(1);
				ImGui::Separator();

				ImGui::TreePop();
			}

			ImGui::Unindent(indentspace);

			// axis oriented bounding box

			ImGui::AlignTextToFramePadding();
			ImGui::Indent(indentspace);

			if (ImGui::TreeNode("Axis Oriented Bounding Box"))
			{
				const glm::vec3 *boundingbox = model->GetOrientedBoundingBox();
				const glm::vec3 extents = boundingbox[0] - boundingbox[7];
				glm::vec3 center;
				center = boundingbox[0];
				center += boundingbox[1];
				center += boundingbox[2];
				center += boundingbox[3];
				center += boundingbox[4];
				center += boundingbox[5];
				center += boundingbox[6];
				center += boundingbox[7];
				center.x /= 8;
				center.y /= 8;
				center.z /= 8;

				ImGui::Columns(4, "mycolumns");
				ImGui::Separator();
				ImGui::Text("Components"); ImGui::NextColumn();
				ImGui::Text("X"); ImGui::NextColumn();
				ImGui::Text("Y"); ImGui::NextColumn();
				ImGui::Text("Z"); ImGui::NextColumn();
				ImGui::Separator();
				ImGui::Text("Min"); ImGui::NextColumn();
				ImGui::TextColored(TextCol0, "%f", boundingbox[7].x); ImGui::NextColumn();
				ImGui::TextColored(TextCol0, "%f", boundingbox[7].y); ImGui::NextColumn();
				ImGui::TextColored(TextCol0, "%f", boundingbox[7].z); ImGui::NextColumn();
				ImGui::Text("Max"); ImGui::NextColumn();
				ImGui::TextColored(TextCol0, "%f", boundingbox[0].x); ImGui::NextColumn();
				ImGui::TextColored(TextCol0, "%f", boundingbox[0].y); ImGui::NextColumn();
				ImGui::TextColored(TextCol0, "%f", boundingbox[0].z); ImGui::NextColumn();
				ImGui::Text("Center"); ImGui::NextColumn();
				ImGui::TextColored(TextCol0, "%f", center.x); ImGui::NextColumn();
				ImGui::TextColored(TextCol0, "%f", center.y); ImGui::NextColumn();
				ImGui::TextColored(TextCol0, "%f", center.z); ImGui::NextColumn();
				ImGui::Text("Extents"); ImGui::NextColumn();
				ImGui::TextColored(TextCol0, "%f", extents.x); ImGui::NextColumn();
				ImGui::TextColored(TextCol0, "%f", extents.y); ImGui::NextColumn();
				ImGui::TextColored(TextCol0, "%f", extents.z); ImGui::NextColumn();
				ImGui::Columns(1);
				ImGui::Separator();

				ImGui::TreePop();
			}

			ImGui::Unindent(indentspace);

			// model matrix

			ImGui::AlignTextToFramePadding();
			ImGui::Indent(indentspace);

			if (ImGui::TreeNode("Model Matrix"))
			{
				float *mptr = model->GetMptr();

				ImGui::Columns(5, "mycolumns");
				ImGui::Separator();
				ImGui::Text("i / j"); ImGui::NextColumn();
				ImGui::Text("0"); ImGui::NextColumn();
				ImGui::Text("1"); ImGui::NextColumn();
				ImGui::Text("2"); ImGui::NextColumn();
				ImGui::Text("3"); ImGui::NextColumn();
				ImGui::Separator();
				ImGui::Text("0"); ImGui::NextColumn();
				ImGui::TextColored(TextCol0, "%f", mptr[0]); ImGui::NextColumn();
				ImGui::TextColored(TextCol0, "%f", mptr[1]); ImGui::NextColumn();
				ImGui::TextColored(TextCol0, "%f", mptr[2]); ImGui::NextColumn();
				ImGui::TextColored(TextCol0, "%f", mptr[3]); ImGui::NextColumn();
				ImGui::Separator();
				ImGui::Text("1"); ImGui::NextColumn();
				ImGui::TextColored(TextCol0, "%f", mptr[4]); ImGui::NextColumn();
				ImGui::TextColored(TextCol0, "%f", mptr[5]); ImGui::NextColumn();
				ImGui::TextColored(TextCol0, "%f", mptr[6]); ImGui::NextColumn();
				ImGui::TextColored(TextCol0, "%f", mptr[7]); ImGui::NextColumn();
				ImGui::Separator();
				ImGui::Text("2"); ImGui::NextColumn();
				ImGui::TextColored(TextCol0, "%f", mptr[8]); ImGui::NextColumn();
				ImGui::TextColored(TextCol0, "%f", mptr[9]); ImGui::NextColumn();
				ImGui::TextColored(TextCol0, "%f", mptr[10]); ImGui::NextColumn();
				ImGui::TextColored(TextCol0, "%f", mptr[11]); ImGui::NextColumn();
				ImGui::Separator();
				ImGui::Text("3"); ImGui::NextColumn();
				ImGui::TextColored(TextCol0, "%f", mptr[12]); ImGui::NextColumn();
				ImGui::TextColored(TextCol0, "%f", mptr[13]); ImGui::NextColumn();
				ImGui::TextColored(TextCol0, "%f", mptr[14]); ImGui::NextColumn();
				ImGui::TextColored(TextCol0, "%f", mptr[15]); ImGui::NextColumn();
				ImGui::Columns(1);
				ImGui::Separator();

				ImGui::TreePop();
			}

			ImGui::Unindent(indentspace);

			// -----------------------------------------------
			// direction vectors

			ImGui::AlignTextToFramePadding();
			ImGui::Indent(indentspace);

			if (ImGui::TreeNode("Direction Matrix"))
			{
				ImGui::Columns(4, "mycolumns");
				ImGui::Separator();
				ImGui::Text("Directions"); ImGui::NextColumn();
				ImGui::Text("X"); ImGui::NextColumn();
				ImGui::Text("Y"); ImGui::NextColumn();
				ImGui::Text("Z"); ImGui::NextColumn();
				ImGui::Separator();
				ImGui::Text("Forward"); ImGui::NextColumn();
				ImGui::TextColored(TextCol0, "%f", model->Forward.x); ImGui::NextColumn();
				ImGui::TextColored(TextCol0, "%f", model->Forward.y); ImGui::NextColumn();
				ImGui::TextColored(TextCol0, "%f", model->Forward.z); ImGui::NextColumn();
				ImGui::Separator();
				ImGui::Text("Right"); ImGui::NextColumn();
				ImGui::TextColored(TextCol0, "%f", model->Right.x); ImGui::NextColumn();
				ImGui::TextColored(TextCol0, "%f", model->Right.y); ImGui::NextColumn();
				ImGui::TextColored(TextCol0, "%f", model->Right.z); ImGui::NextColumn();
				ImGui::Separator();
				ImGui::Text("Up"); ImGui::NextColumn();
				ImGui::TextColored(TextCol0, "%f", model->Up.x); ImGui::NextColumn();
				ImGui::TextColored(TextCol0, "%f", model->Up.y); ImGui::NextColumn();
				ImGui::TextColored(TextCol0, "%f", model->Up.z); ImGui::NextColumn();
				ImGui::Columns(1);
				ImGui::Separator();

				ImGui::TreePop();
			}

			ImGui::Unindent(indentspace);

			// -----------------------------------------------

			ImGui::TreePop();
            
		}

		ImGui::Unindent(indentspace);

		ImGui::EndChild();

	}
    */
}

