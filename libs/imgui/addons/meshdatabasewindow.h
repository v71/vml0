#pragma once

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

class ObjectDataBaseNode
{

	public:

		vml::objects::Object3d* AttachedObject;
		std::vector<vml::models::Model3d*> AttachedModel;

		// ----------------------------------------------------------
		// ctor / dtor

		ObjectDataBaseNode(vml::objects::Object3d *object, vml::models::Model3d *model)
		{
			AttachedObject = object;
			AttachedModel.emplace_back(model);
		}

		~ObjectDataBaseNode()
		{}

};

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

class MeshDataBaseNode
{

	public:

		vml::meshes::Mesh3d *Mesh;
		std::vector<vml::models::Model3d*> AttachedModel;
		std::multimap<std::string, ObjectDataBaseNode> ObjectCache;

		// ----------------------------------------------------------
		// ctor / dtor

		MeshDataBaseNode(vml::meshes::Mesh3d *mesh, vml::objects::Object3d *object, vml::models::Model3d *model)
		{
			Mesh = mesh;
			ObjectCache.insert(std::pair<std::string, ObjectDataBaseNode>(object->GetScreenName(), ObjectDataBaseNode(object, model)));
			AttachedModel.emplace_back(model);
		}

		~MeshDataBaseNode()
		{}

};

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

class MeshDataBase
{

	public:

        bool meshwindow_open;
		std::multimap<std::string, MeshDataBaseNode> MeshCache;

		// ----------------------------------------------------------
		// 

		void Clear()
		{
			MeshCache.clear();
		}

		// ----------------------------------------------------------
		// 

		void Add(vml::meshes::Mesh3d *mesh, vml::objects::Object3d *object, vml::models::Model3d *model)
		{
			const std::string &key = mesh->GetResourceFileName();

			auto it = MeshCache.find(key);

			if (it == MeshCache.end())
			{
				MeshCache.insert(std::pair<std::string, MeshDataBaseNode>(key, MeshDataBaseNode(mesh, object, model)));
			}
			else
			{
				auto jt = (*it).second.ObjectCache.find(object->GetScreenName());

				if (jt == (*it).second.ObjectCache.end())
				{
					(*it).second.ObjectCache.insert(std::pair<std::string, ObjectDataBaseNode>(key, ObjectDataBaseNode(object, model)));

				}
				else
				{
					(*jt).second.AttachedModel.emplace_back(model);
				}
			}
		}

		// ----------------------------------------------------------
		// 

		void UpdateMeshDataBase() 
		{
			Clear();
           /*
			for (size_t i = 0; i < vml::ObjectManager->Objects.size(); ++i)
			{
				vml::objects::Object3d* object = vml::ObjectManager->Objects[i];

				for (size_t j = 0; j < object->GetModelsCount(); ++j)
				{
					vml::models::Model3d* model = object->GetModel((int)j);

					vml::meshes::Mesh3d *mesh = model->GetMesh();

					Add(mesh, object, model);
				}
			}
           */
		}

		// -----------------------------------------------------------
		//

		void DrawModelTree(vml::objects::Object3d *object, vml::models::Model3d *model, ImVec4 &TextCol0, int indentspace) const
		{
			ImGuiTreeNodeFlags nodeFlags = ((object->GetCurrentModel() == model) ? ImGuiTreeNodeFlags_Selected : 0);

			nodeFlags |= ImGuiTreeNodeFlags_OpenOnArrow | ImGuiTreeNodeFlags_OpenOnDoubleClick | ImGuiTreeNodeFlags_SpanAvailWidth;

			size_t n = model->GetChildCount();

			if (n == 0)
			{
				nodeFlags |= ImGuiTreeNodeFlags_Leaf;
				nodeFlags |= ImGuiTreeNodeFlags_Bullet;
			}

			ImGui::Indent(indentspace);

			bool nodeOpen = ImGui::TreeNodeEx(model->GetScreenName().c_str(), nodeFlags, model->GetScreenName().c_str());

			if (ImGui::IsItemClicked())
			{
				object->SetCurrentModel(model);
			}

			if (nodeOpen)
			{
				for (size_t i = 0; i < n; ++i)
				{
					DrawModelTree(object, model->GetChild(i), TextCol0, indentspace);
				}

				ImGui::TreePop();
			}

			ImGui::Unindent(indentspace);

		}

        // -----------------------------------------------------------
        //

        void DrawColliderTree(vml::objects::Object3d *object, ImVec4 &TextCol0, int indentspace) const
        {

            ImGuiTreeNodeFlags nodeFlags = ImGuiTreeNodeFlags_OpenOnArrow | ImGuiTreeNodeFlags_OpenOnDoubleClick |
                                           ImGuiTreeNodeFlags_SpanAvailWidth | ImGuiTreeNodeFlags_Bullet;

            ImGui::Indent(indentspace);

           for (size_t i = 0; i < object->GetEllipsoidCollidersCount(); ++i)
            {
                vml::geo3d::collisions::EllipsoidCollider* collider = object->GetEllipsoidCollider(i);

                std::string name = "Collider ( " + vml::strings::StringConverter::FromIntToString(i)+" ) "+collider->GetAttachedModel()->GetScreenName();

                if ( ImGui::TreeNodeEx(name.c_str(), nodeFlags, name.c_str()) )
                {

                    ImGui::Columns(2, "mycolumns");
                    ImGui::Separator();
                    ImGui::Text("Property"); ImGui::NextColumn();
                    ImGui::Text("Value"); ImGui::NextColumn();
                    ImGui::Separator();

                    ImGui::Text("Model Attached");
                    ImGui::NextColumn();
                    ImGui::TextColored(TextCol0, "%s", collider->GetAttachedModel()->GetScreenName().c_str());
                    ImGui::NextColumn();

                    ImGui::TextColored(TextCol0, "Visible");
                    ImGui::NextColumn();
                    bool rendermode = collider->Visible;
                    ToggleButton("Collider Visible :", &rendermode);
                    ImGui::NextColumn();
                    if (rendermode == 0) {collider->Visible = 0; ImGui::NextColumn(); }
                    if (rendermode == 1) {collider->Visible = 1; ImGui::NextColumn(); }

                    ImGui::NextColumn();

                    if (ImGui::TreeNode("Relative Position to Model"))
                    {
                        const glm::vec3 pos = collider->RelativePosition;

                        ImGui::Columns(4, "mycolumns");
                        ImGui::Separator();
                        ImGui::Text("Components"); ImGui::NextColumn();
                        ImGui::Text("X"); ImGui::NextColumn();
                        ImGui::Text("Y"); ImGui::NextColumn();
                        ImGui::Text("Z"); ImGui::NextColumn();
                        ImGui::Separator();
                        ImGui::Text("Position"); ImGui::NextColumn();
                        ImGui::TextColored(TextCol0, "%f", pos.x); ImGui::NextColumn();
                        ImGui::TextColored(TextCol0, "%f", pos.y); ImGui::NextColumn();
                        ImGui::TextColored(TextCol0, "%f", pos.z); ImGui::NextColumn();

                        ImGui::Columns(1);
                        ImGui::Separator();

                        ImGui::TreePop();
                    }

                    ImGui::NextColumn();
                    ImGui::NextColumn();

                    if (ImGui::TreeNode("Radii"))
                    {
                        const glm::vec3 pos = collider->GetRadii();

                        ImGui::Columns(4, "mycolumns");
                        ImGui::Separator();
                        ImGui::Text("Components"); ImGui::NextColumn();
                        ImGui::Text("X"); ImGui::NextColumn();
                        ImGui::Text("Y"); ImGui::NextColumn();
                        ImGui::Text("Z"); ImGui::NextColumn();
                        ImGui::Separator();
                        ImGui::Text("Radius"); ImGui::NextColumn();
                        ImGui::TextColored(TextCol0, "%f", pos.x);
                        ImGui::NextColumn();
                        ImGui::TextColored(TextCol0, "%f", pos.y);
                        ImGui::NextColumn();
                        ImGui::TextColored(TextCol0, "%f", pos.z);
                        ImGui::NextColumn();

                        ImGui::Columns(1);
                        ImGui::Separator();

                        ImGui::TreePop();
                    }

                    ImGui::NextColumn();
                    ImGui::NextColumn();

                    if (ImGui::TreeNode("Position"))
                    {
                        const glm::vec3 pos = collider->GetPosition();

                        ImGui::Columns(4, "mycolumns");
                        ImGui::Separator();
                        ImGui::Text("Position"); ImGui::NextColumn();
                        ImGui::Text("X"); ImGui::NextColumn();
                        ImGui::Text("Y"); ImGui::NextColumn();
                        ImGui::Text("Z"); ImGui::NextColumn();
                        ImGui::Separator();
                        ImGui::Text("Components"); ImGui::NextColumn();
                        ImGui::TextColored(TextCol0, "%f", pos.x);
                        ImGui::NextColumn();
                        ImGui::TextColored(TextCol0, "%f", pos.y);
                        ImGui::NextColumn();
                        ImGui::TextColored(TextCol0, "%f", pos.z);
                        ImGui::NextColumn();

                        ImGui::Columns(1);
                        ImGui::Separator();

                        ImGui::TreePop();
                    }

                    ImGui::NextColumn();
                    ImGui::NextColumn();

                    if (ImGui::TreeNode("Right Vector"))
                    {
                        const glm::vec3 pos = collider->GetRightVector();

                        ImGui::Columns(4, "mycolumns");
                        ImGui::Separator();
                        ImGui::Text("Vector"); ImGui::NextColumn();
                        ImGui::Text("X"); ImGui::NextColumn();
                        ImGui::Text("Y"); ImGui::NextColumn();
                        ImGui::Text("Z"); ImGui::NextColumn();
                        ImGui::Separator();
                        ImGui::Text("Vector"); ImGui::NextColumn();
                        ImGui::TextColored(TextCol0, "%f", pos.x);
                        ImGui::NextColumn();
                        ImGui::TextColored(TextCol0, "%f", pos.y);
                        ImGui::NextColumn();
                        ImGui::TextColored(TextCol0, "%f", pos.z);
                        ImGui::NextColumn();

                        ImGui::Columns(1);
                        ImGui::Separator();

                        ImGui::TreePop();
                    }

                    ImGui::NextColumn();
                    ImGui::NextColumn();

                    if (ImGui::TreeNode("Up Vector"))
                    {
                        const glm::vec3 pos = collider->GetUpVector();

                        ImGui::Columns(4, "mycolumns");
                        ImGui::Separator();
                        ImGui::Text("Vector"); ImGui::NextColumn();
                        ImGui::Text("X"); ImGui::NextColumn();
                        ImGui::Text("Y"); ImGui::NextColumn();
                        ImGui::Text("Z"); ImGui::NextColumn();
                        ImGui::Separator();
                        ImGui::Text("Vector"); ImGui::NextColumn();
                        ImGui::TextColored(TextCol0, "%f", pos.x);
                        ImGui::NextColumn();
                        ImGui::TextColored(TextCol0, "%f", pos.y);
                        ImGui::NextColumn();
                        ImGui::TextColored(TextCol0, "%f", pos.z);
                        ImGui::NextColumn();

                        ImGui::Columns(1);
                        ImGui::Separator();

                        ImGui::TreePop();
                    }


                    ImGui::NextColumn();
                    ImGui::NextColumn();

                    if (ImGui::TreeNode("Forward Vector"))
                    {
                        const glm::vec3 pos = collider->GetForwardVector();

                        ImGui::Columns(4, "mycolumns");
                        ImGui::Separator();
                        ImGui::Text("Vector"); ImGui::NextColumn();
                        ImGui::Text("X"); ImGui::NextColumn();
                        ImGui::Text("Y"); ImGui::NextColumn();
                        ImGui::Text("Z"); ImGui::NextColumn();
                        ImGui::Separator();
                        ImGui::Text("Vector"); ImGui::NextColumn();
                        ImGui::TextColored(TextCol0, "%f", pos.x);
                        ImGui::NextColumn();
                        ImGui::TextColored(TextCol0, "%f", pos.y);
                        ImGui::NextColumn();
                        ImGui::TextColored(TextCol0, "%f", pos.z);
                        ImGui::NextColumn();

                        ImGui::Columns(1);
                        ImGui::Separator();

                        ImGui::TreePop();
                    }

                    ImGui::NextColumn();
                    ImGui::NextColumn();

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
                        ImGui::TextColored(TextCol0, "%f", collider->GetForwardVector().x); ImGui::NextColumn();
                        ImGui::TextColored(TextCol0, "%f", collider->GetForwardVector().y); ImGui::NextColumn();
                        ImGui::TextColored(TextCol0, "%f", collider->GetForwardVector().z); ImGui::NextColumn();
                        ImGui::Separator();
                        ImGui::Text("Right"); ImGui::NextColumn();
                        ImGui::TextColored(TextCol0, "%f", collider->GetRightVector().x); ImGui::NextColumn();
                        ImGui::TextColored(TextCol0, "%f", collider->GetRightVector().y); ImGui::NextColumn();
                        ImGui::TextColored(TextCol0, "%f", collider->GetRightVector().z); ImGui::NextColumn();
                        ImGui::Separator();
                        ImGui::Text("Up"); ImGui::NextColumn();
                        ImGui::TextColored(TextCol0, "%f", collider->GetUpVector().x); ImGui::NextColumn();
                        ImGui::TextColored(TextCol0, "%f", collider->GetUpVector().y); ImGui::NextColumn();
                        ImGui::TextColored(TextCol0, "%f", collider->GetUpVector().z); ImGui::NextColumn();
                        ImGui::Columns(1);
                        ImGui::Separator();

                        ImGui::TreePop();
                    }

                    ImGui::Columns(1);
                 //   ImGui::Separator();

                    ImGui::TreePop();

                }

            }

            ImGui::Unindent(indentspace);

        }

        // -----------------------------------------------------------
        //

        void ShowMeshWindow()
        {
           
            ImGui::SetNextWindowSize(ImVec2(500, 440), ImGuiCond_FirstUseEver);

            if (ImGui::Begin("Mesh Window", &meshwindow_open, ImGuiWindowFlags_None))
            {

                ImVec4 TextCol0 = ImVec4(1, 1, 0, 1);

                int indentspace = 20;
                int spacing = 10;

                size_t headerID = 0;
                size_t objectID = 0;

                ImGuiWindowFlags window_flags = ImGuiWindowFlags_HorizontalScrollbar;

                ImGui::BeginChild("Child0", ImVec2(-FLT_MIN, 0.0f), false, window_flags);

                for (auto it = MeshCache.begin(); it != MeshCache.end(); ++it)
                {

                    vml::meshes::Mesh3d *mesh = (*it).second.Mesh;
                    char label[32] = { 0 };
                    sprintf_s(label, "%d", (int)headerID);
                    std::string text = "Mesh #" + std::string(label) + "		( " + mesh->GetResourceFileName() + " )";

                    if (ImGui::CollapsingHeader(text.c_str()))
                    {
                        ImGui::PushID((int)headerID);

                        // mesh properties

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
                            ImGui::TextColored(TextCol0, "%s", mesh->GetAssetType().c_str());

                            ImGui::NextColumn();
                            ImGui::Text("Resource FileName");
                            ImGui::NextColumn();
                            ImGui::TextColored(TextCol0, "%s", mesh->GetResourceFileName().c_str());

                            ImGui::NextColumn();
                            ImGui::Text("Vertices");
                            ImGui::NextColumn();
                            ImGui::TextColored(TextCol0, "%d", mesh->GetVertexCount());

                            ImGui::NextColumn();
                            ImGui::Text("Surfaces");
                            ImGui::NextColumn();
                            ImGui::TextColored(TextCol0, "%d", mesh->GetSurfaceCount());

                            ImGui::NextColumn();
                            ImGui::Text("Indices");
                            ImGui::NextColumn();
                            ImGui::TextColored(TextCol0, "%d", mesh->GetIndicesCount());

                            ImGui::NextColumn();
                            ImGui::Text("Instances");
                            ImGui::NextColumn();
                            ImGui::TextColored(TextCol0, "%d", mesh->GetInstancesCount());

                            ImGui::NextColumn();
                            ImGui::Text("Vertex Array Object");
                            ImGui::NextColumn();
                            ImGui::TextColored(TextCol0, "%d", mesh->GetVAOId());

                            ImGui::NextColumn();
                            ImGui::Text("Vertex Buffer Object");
                            ImGui::NextColumn();
                            ImGui::TextColored(TextCol0, "%d", mesh->GetVBOId());

                            ImGui::NextColumn();
                            ImGui::Text("Index Buffer Object");
                            ImGui::NextColumn();
                            ImGui::TextColored(TextCol0, "%d", mesh->GetIBOId());

                            ImGui::Columns(1);
                            ImGui::Separator();

                            ImGui::TreePop();

                        }

                        ImGui::Unindent(indentspace);

                        // -----------------------------------------------
                        // direction vectors

                        ImGui::AlignTextToFramePadding();
                        ImGui::Indent(indentspace);

                        ImGui::PushID((int)objectID);

                        if (ImGui::TreeNode("Attached Object(s)"))
                        {
                            size_t j = 0;

                            for (auto jt = (*it).second.ObjectCache.begin(); jt != (*it).second.ObjectCache.end(); ++jt)
                            {
                                vml::objects::Object3d *object = (*jt).second.AttachedObject;
                                char label[32] = { 0 };
                                sprintf_s(label, "%d", (int)j);
                                std::string text = "Object #" + std::string(label) + "		( " + object->GetScreenName() + " )";

                                ImGui::AlignTextToFramePadding();
                                ImGui::Indent(indentspace);

                                if (ImGui::TreeNode(text.c_str()))
                                {
                                    ImGui::Columns(2, "mycolumns");
                                    ImGui::Separator();
                                    ImGui::Text("Attached Model(s)"); ImGui::NextColumn();
                                    ImGui::Text("ScreenName"); ImGui::NextColumn();
                                    ImGui::Separator();

                                    size_t k = 0;

                                    for (auto kt = (*jt).second.AttachedModel.begin(); kt != (*jt).second.AttachedModel.end(); ++kt)
                                    {
                                        char label[32] = { 0 };
                                        sprintf_s(label, "%d", (int)k);
                                        std::string text = "Model #" + std::string(label);

                                        ImGui::Text(text.c_str());
                                        ImGui::NextColumn();
                                        ImGui::TextColored(TextCol0, "%s", (*kt)->GetScreenName().c_str());
                                        ImGui::NextColumn();

                                        k++;
                                    }

                                    ImGui::Columns(1);
                                    ImGui::Separator();
                                    ImGui::TreePop();

                                }

                                ImGui::Unindent(indentspace);

                                j++;


                            }

                            ImGui::TreePop();
                        }

                        objectID++;

                        ImGui::PopID();

                        ImGui::Unindent(indentspace);

                        ImGui::AlignTextToFramePadding();
                        ImGui::Indent(indentspace);

                        if (ImGui::TreeNode("Geometry"))
                        {

                            // radius 

                            ImGui::AlignTextToFramePadding();
                            ImGui::Indent(indentspace);

                            if (ImGui::TreeNode("Radius"))
                            {
                                ImGui::Separator();
                                ImGui::AlignTextToFramePadding();
                                ImGui::Indent(indentspace);
                                ImGui::TextColored(ImVec4(1, 1, 1, 1), "Value : "); ImGui::SameLine();
                                ImGui::TextColored(TextCol0, "%f", mesh->GetRadius());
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

                                const glm::vec3 &boundingboxmin = mesh->GetBoundingBoxMin();
                                const glm::vec3 &boundingboxmax = mesh->GetBoundingBoxMax();
                                const glm::vec3 &extents = mesh->GetBoundingBoxExtents();
                                glm::vec3 center = (boundingboxmin + boundingboxmax)*0.5f;

                                ImGui::Columns(4, "mycolumns");
                                ImGui::Separator();
                                ImGui::Text("Components"); ImGui::NextColumn();
                                ImGui::Text("X"); ImGui::NextColumn();
                                ImGui::Text("Y"); ImGui::NextColumn();
                                ImGui::Text("Z"); ImGui::NextColumn();
                                ImGui::Separator();
                                ImGui::Text("Min"); ImGui::NextColumn();
                                ImGui::TextColored(TextCol0, "%f", boundingboxmin.x); ImGui::NextColumn();
                                ImGui::TextColored(TextCol0, "%f", boundingboxmin.y); ImGui::NextColumn();
                                ImGui::TextColored(TextCol0, "%f", boundingboxmin.z); ImGui::NextColumn();
                                ImGui::Text("Max"); ImGui::NextColumn();
                                ImGui::TextColored(TextCol0, "%f", boundingboxmax.x); ImGui::NextColumn();
                                ImGui::TextColored(TextCol0, "%f", boundingboxmax.y); ImGui::NextColumn();
                                ImGui::TextColored(TextCol0, "%f", boundingboxmax.z); ImGui::NextColumn();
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

                            ImGui::TreePop();


                        }

                        ImGui::Unindent(indentspace);

                        ImGui::PopID();

                    }

                    headerID++;

                }

                ImGui::EndChild();

            }

            ImGui::End();
           
        }

		// ----------------------------------------------------------
		// 

		void Dump()
		{
			for (auto it = MeshCache.begin(); it != MeshCache.end(); ++it)
			{
				vml::os::Trace("Mesh : %s\n", (*it).second.Mesh->GetResourceFileName().c_str());

				for (auto jt = (*it).second.ObjectCache.begin(); jt != (*it).second.ObjectCache.end(); ++jt)
				{
					vml::os::Trace("		Object : %s\n", (*jt).second.AttachedObject->GetScreenName().c_str());

					for (auto kt = (*jt).second.AttachedModel.begin(); kt != (*jt).second.AttachedModel.end(); ++kt)
					{
						vml::os::Trace("			Model : %s\n", (*kt)->GetScreenName().c_str());

					}
				}

			}
		}

		// ----------------------------------------------------------
		// ctor / dtor

		MeshDataBase()
		{
            meshwindow_open = false;
        }

        ~MeshDataBase()
		{}

};


