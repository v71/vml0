#pragma once

// -----------------------------------------------------------
//	
/*
static void ShowCurrentObjectPage(const MeshDataBase &MDBase,vml::objects::Object3d *object, vml::models::Model3d *model,bool &showwindow,bool &nofilenameassignederror)
{
   
    int indentspace = 20;
	ImVec4 TextCol0 = ImVec4(1, 1, 0, 1);
  
	if (object == nullptr)
	{
		ImGuiWindowFlags window_flags = ImGuiWindowFlags_HorizontalScrollbar;
		ImGui::BeginChild("Child1", ImVec2(-FLT_MIN, 0.0f), false, window_flags);
		int currentwidth = ImGui::GetWindowSize().x;
		int currentheight = ImGui::GetWindowSize().y;
		ImGui::SetCursorPosX((currentwidth - 130) / 2);
		ImGui::SetCursorPosY((currentheight) / 2);
		ImGui::TextColored(TextCol0, "NO OBJECT SELECTED");
		ImGui::EndChild();
		return;
	}

	char label[32] = { 0 };
	sprintf_s(label, "%d", object->GetId());
	std::string text = "Object #" + std::string(label) + " ( " + object->GetScreenName() + " )";

//	if (object->GetModelsCount() == 1)
//	{
//		model = object->GetRootModel();
//		object->SetCurrentModel(model);
//	}

	if (ImGui::CollapsingHeader(text.c_str()))
	{
		ImGuiWindowFlags window_flags = ImGuiWindowFlags_HorizontalScrollbar;

		ImGui::BeginChild("Child1", ImVec2(-FLT_MIN, 0.0f), false, window_flags);

		// object properties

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
			ImGui::TextColored(TextCol0, "%s", object->GetObjectType().c_str());
			ImGui::NextColumn();
            ImGui::Text("FileName");
			ImGui::NextColumn();
            if (object->IsFileNameSet())
                ImGui::TextColored(TextCol0, "%s", object->GetFileName().c_str());
            else
                ImGui::TextColored(TextCol0, "No FileName Assigned");
            ImGui::NextColumn();
            ImGui::Text("ScreenName");
			ImGui::NextColumn();
			ImGui::TextColored(TextCol0, "%s", object->GetScreenName().c_str());
			ImGui::NextColumn();
			ImGui::Text("Object Id");
			ImGui::NextColumn();
			ImGui::TextColored(TextCol0, "%d", object->GetId());
			ImGui::NextColumn();
			ImGui::Text("Selected Model");
			ImGui::NextColumn();
			vml::models::Model3d *currentmodel = object->GetCurrentModel();
			if (currentmodel)
				ImGui::TextColored(TextCol0, "%s", currentmodel->GetScreenName().c_str());
			else
				ImGui::TextColored(TextCol0, "No Model Selected");

            
            ImGui::NextColumn();

        //            ImGui::Text("Show Object Script");
        //    ImGui::NextColumn();
//
 //           if (ImGui::Button("Show"))
  //          {
   //             vml::os::Trace("%s", object->GetFileName().c_str());
//
  //              if (object->IsFileNameSet())
   //             {
    //                showwindow = 1;
    //                nofilenameassignederror = 0;
     //           }
      //          
       //         else
       //         {
       //             showwindow = 0;
       //             nofilenameassignederror = 1;
        //        }
         //       
         //   }
//
        //    ImGui::Separator();
        //    ImGui::Columns(1);
        
            ImGui::TreePop();

        }

		ImGui::Unindent(indentspace);

		// flags

		ImGui::AlignTextToFramePadding();
		ImGui::Indent(indentspace);

		if (ImGui::TreeNode("Internal Flags"))
		{
			bool  c1 = object->IsFinalized();
			bool  c3 = object->IsObjectInFrustum();
			bool  c4 = object->IsObjectIntersectedByFrustum();
			bool  c5 = object->IsObjectOutOfFrustum();
			bool  c6 = object->IsHovered();
			bool  c7 = object->IsSelected();
			bool  c8 = object->IsRenderModeWire();
			bool  c9 = object->IsRenderModeSolid();
			bool c10 = object->IsAABoundingBoxVisible();
			bool c11 = object->IsAOBoundingBoxVisible();
			bool c12 = object->IsBoundingSphereVisible();
			bool c20 = object->IsRotationModeEuler();
			bool c21 = object->IsRotationModeQuaternions();
			char label[32] = { 0 };
			sprintf_s(label, "%d", object->GetFlags());

			ImGui::Separator();
			ImGui::AlignTextToFramePadding();
			ImGui::Indent(indentspace);
			ImGui::TextColored(ImVec4(1, 1, 1, 1), "Flag Value : ");
			ImGui::SameLine();
			ImGui::TextColored(TextCol0, "%s", label);
			ImGui::Separator();
			ImGui::Checkbox("Finalized", &c1);
			ImGui::Checkbox("Frustum In", &c3);
			ImGui::Checkbox("Frustum Intersected", &c4);
			ImGui::Checkbox("Frustum Out", &c5);
			ImGui::Checkbox("Hovered", &c6);
			ImGui::Checkbox("Selected", &c7);
			ImGui::Checkbox("Render Mode Wire", &c8);
			ImGui::Checkbox("Render Mode Solid", &c9);
			ImGui::Checkbox("Draw Axis Aligned Bounding Box", &c10);
			ImGui::Checkbox("Draw Axis Oriented Bounding Box", &c11);
			ImGui::Checkbox("Draw Bounding Sphere", &c12);
            ImGui::Separator();
			ImGui::Unindent(indentspace);
			ImGui::TreePop();
		}

		ImGui::Unindent(indentspace);

		// model tree

		ImGui::AlignTextToFramePadding();
		ImGui::Indent(indentspace);

		char label1[32] = { 0 };
		sprintf_s(label1, "Model Tree ( %d Models )", (int)object->GetModelsCount());

		if (ImGui::TreeNode(label1))
		{
			MDBase.DrawModelTree(object, object->GetRootModel(), TextCol0, indentspace);
			ImGui::TreePop();
			ImGui::Separator();
		}
		ImGui::Unindent(indentspace);

        // collider tree

        ImGui::AlignTextToFramePadding();
        ImGui::Indent(indentspace);

        char label2[32] = { 0 };
        sprintf_s(label2, "Collider Tree ( %d Colliders )", (int)object->GetCollidersCount());

        if (ImGui::TreeNode(label2))
        {
            MDBase.DrawColliderTree(object, TextCol0, indentspace);
            ImGui::TreePop();
            ImGui::Separator();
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
			if (object->IsRenderModeSolid()) rendermode = 1;
			ToggleButton("RenderModeSolid :", &rendermode);
			if (rendermode == 0) { ImGui::NextColumn(); ImGui::TextColored(TextCol0, "Off"); object->SetDebugRenderWire(); ImGui::NextColumn(); }
			if (rendermode == 1) { ImGui::NextColumn(); ImGui::TextColored(TextCol0, "On"); object->SetDebugRenderSolid(); ImGui::NextColumn(); }
			ImGui::TextColored(TextCol0, "Axis Aligned Bounding Box");
			ImGui::NextColumn();
			static bool drawaaboundingbox = 0;
			if (object->IsAABoundingBoxVisible()) drawaaboundingbox = 1;
			ToggleButton("Draw0", &drawaaboundingbox);
			if (drawaaboundingbox == 0) { ImGui::NextColumn(); ImGui::TextColored(TextCol0, "Off"); object->SetAABoundingBoxToFalse(); ImGui::NextColumn(); }
			if (drawaaboundingbox == 1) { ImGui::NextColumn(); ImGui::TextColored(TextCol0, "On"); object->SetAABoundingBoxToTrue(); ImGui::NextColumn(); }
			ImGui::TextColored(TextCol0, "Axis Oriented Bounding Box");
			ImGui::NextColumn();
			static bool drawaoboundingbox = 0;
			if (object->IsAOBoundingBoxVisible()) drawaoboundingbox = 1;
			ToggleButton("Draw1", &drawaoboundingbox);
			if (drawaoboundingbox == 0) { ImGui::NextColumn(); ImGui::TextColored(TextCol0, "Off"); object->SetAOBoundingBoxToFalse(); ImGui::NextColumn(); }
			if (drawaoboundingbox == 1) { ImGui::NextColumn(); ImGui::TextColored(TextCol0, "On"); object->SetAOBoundingBoxToTrue(); ImGui::NextColumn(); }
			ImGui::TextColored(TextCol0, "Bounding Sphere");
			ImGui::NextColumn();
			static bool drawboundingsphere = 0;
			if (object->IsBoundingSphereVisible()) drawboundingsphere = 1;
			ToggleButton("Draw2", &drawboundingsphere);
			if (drawboundingsphere == 0) { ImGui::NextColumn(); ImGui::TextColored(TextCol0, "Off");  object->SetBoundingSphereToFalse(); ImGui::NextColumn(); }
			if (drawboundingsphere == 1) { ImGui::NextColumn(); ImGui::TextColored(TextCol0, "On"); object->SetBoundingSphereToTrue(); ImGui::NextColumn(); }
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

			if (ImGui::TreeNode("Radius"))
			{
				ImGui::Separator();
				ImGui::AlignTextToFramePadding();
				ImGui::Indent(indentspace);
				ImGui::TextColored(ImVec4(1, 1, 1, 1), "Value : "); ImGui::SameLine();
				ImGui::TextColored(TextCol0, "%f", object->GetRadius());
				ImGui::Separator();
				ImGui::Unindent(indentspace);
				ImGui::TreePop();
			}

			ImGui::Unindent(indentspace);

			ImGui::AlignTextToFramePadding();
			ImGui::Indent(indentspace);

			if (ImGui::TreeNode("Axis Aligned Bounding Box"))
			{

				const glm::vec3 *boundingbox = object->GetAlignedBoundingBox();
				const glm::vec3 &center = object->GetBoundingBoxCenter();
				const glm::vec3 &extents = object->GetBoundingBoxExtents();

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

				ImGui::Separator();
				ImGui::Columns(1);

				ImGui::TreePop();
			}

			ImGui::Unindent(indentspace);

			ImGui::AlignTextToFramePadding();
			ImGui::Indent(indentspace);

			if (ImGui::TreeNode("Axis Oriented Bounding Box"))
			{
				const glm::vec3 *boundingbox = object->GetOrientedBoundingBox();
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

				ImGui::Separator();
				ImGui::Columns(1);

				ImGui::TreePop();
			}

			ImGui::Unindent(indentspace);

			ImGui::TreePop();
		}

		ImGui::Unindent(indentspace);

		ImGui::EndChild();
       
	}
  
}
*/
