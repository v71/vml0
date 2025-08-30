#pragma once

////////////////////////////////////////////////////////////////////////////////////
//	This source file is part of v71's engine
//
//	Copyright (c) 2011-2016 v71 
//
//	Permission is hereby granted, free of charge, to any person obtaining a copy
//	of this software and associated documentation files (the "Software"), to deal
//	in the Software without restriction, including without limitation the rights
//	to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
//	copies of the Software, and to permit persons to whom the Software is
//	furnished to do so, subject to the following conditions:
//
//	The above copyright notice and this permission notice shall be included in
//	all copies or substantial portions of the Software.
//
//	THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
//	IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
//	FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
//	AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
//	LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
//	OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
//	THE SOFTWARE.

#include <vml\libs\imgui\imgui.h>
#include <vml\libs\imgui\imgui_internal.h>
#include <vml\libs\imgui\imgui_impl_opengl3.h>
#include <vml\libs\imgui\imgui_impl_glfw.h>

// addons

#include <vml\libs\imgui\addons\imgloader.h>
#include <vml\libs\imgui\addons\styles.h>
#include <vml\libs\imgui\addons\meshdatabasewindow.h>
#include <vml\libs\imgui\addons\objectswindow.h>
#include <vml\libs\imgui\addons\modelswindow.h>
#include <vml\libs\imgui\addons\systemwindow.h>
//#include <vml\libs\imgui\addons\imfilebrowser.h>

///////////////////////////////////////////////////////////////////////////////////////////////

namespace vml
{
	class DearImGUI
	{
		private:
			
			// -----------------------------------------------------------
			//
			
			vml::objects::Object3d *SelectedObject;
			vml::meshes::Mesh3d  *SelectedMesh;
			vml::models::Model3d *SelectedModel;
			std::string GameProjectDir;
			int SelectedOctreeNode;

			// windows flags

			bool ObjectWindowOpen;
			bool CurrentObjectWindowOpen;
			bool OctTreeWindowOpen;
//			bool RenderedObjectWindowOpen;
//			bool ObjectsInDataBasWindowOpen;
//			bool LogwiWdowOpen;
//			bool AddNewObjectOpen;
//			bool ObjectScriptWindowOpen;
//			bool NoObjectScriptWindowErrorOpen;
			std::string ScreenNameToAssign;

			// error flags

//			bool NoObjectScreenNameGiven;
//			bool ObjectScreenNameAlreadyExists;
//			bool NoObjectsPreFabSelected;
//			bool NoObjectScriptAssigned;
			
			// selection

//			bool SelectingObjectsOn;
//			bool MovingObjectsOn;

			// mouse states

			bool MouseDragState;
			bool MouseMoveState;
			int OldMouseX;
			int OldMouseY;
		
			// fonts

			ImFont* Font1;
			ImFont* Font2;

			MeshDataBase MDBase;

			void ShowCurrentObjectWindow(vml::objects::Object3d *object)
			{
								
				int indentspace = 20;
				ImVec4 TextCol0 = ImVec4(1, 1, 0, 1);
				std::string text;

				char label[32] = { 0 };
				sprintf_s(label, "%d", object->GetId());
				text = "Object #" + std::string(label) + " ( " + object->GetScreenName() + " )";

				if (ImGui::Begin("Current Object Window", &CurrentObjectWindowOpen, ImGuiWindowFlags_None))
				{
									
					// properties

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
						ImGui::Separator();
						ImGui::Unindent(indentspace);
						ImGui::TreePop();
					}
					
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

					// Debug Drawing Flags

					ImGui::AlignTextToFramePadding();
					ImGui::Indent(indentspace);

					if (ImGui::TreeNode("Debug Drawing Flags"))
					{
						
						ImGui::AlignTextToFramePadding();
						ImGui::Indent(indentspace);
						ImGui::Columns(3, "mycolumns");
					//	ImGui::Separator();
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
						ImGui::Unindent(indentspace);

					}

					ImGui::Unindent(indentspace);
					
					// Geometry

					ImGui::AlignTextToFramePadding();
					ImGui::Indent(indentspace);

					if (ImGui::TreeNode("Geometry"))
					{
						
						// radius info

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
						
						// axis aligned bounding box  info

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

						// axis oriented bounding box  info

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
					sprintf_s(label2, "Collider Tree ( %d Colliders )", (int)object->GetEllipsoidCollidersCount());

					if (ImGui::TreeNode(label2))
					{
						MDBase.DrawColliderTree(object, TextCol0, indentspace);
						ImGui::TreePop();
						ImGui::Separator();
					}

					ImGui::Unindent(indentspace);
					
				}
				
				ImGui::End();
				
			}

			// -----------------------------------------------------------
			//

			void ShowObjectWindow()
			{
				
				//ImGui::SetNextWindowSize(ImVec2(500, 440), ImGuiCond_FirstUseEver);

				ImGui::SetNextWindowSizeConstraints(ImVec2(190, 180), ImVec2(FLT_MAX, FLT_MAX));          

				if (ImGui::Begin("Object Window", &ObjectWindowOpen, ImGuiWindowFlags_None))
				{
					
					ImGui::Columns(2, "mycolumns");
					ImGui::Separator();
					ImGui::Text("Object #"); ImGui::NextColumn();
					ImGui::Text("Name"); ImGui::NextColumn();

					ImGui::Separator();

					for (int i = 0; i < vml::ObjectManager->Objects.size(); i++)
					{
						char label[32] = { 0 };

						sprintf_s(label, "%d", i);

						// if mouse is clicked on this item, select it

						if (ImGui::Selectable(label, SelectedObject == vml::ObjectManager->Objects[i], ImGuiSelectableFlags_SpanAllColumns))
						{
							vml::ObjectManager->SetAllObjectsSelectedStateToFalse(vml::objects::Object3d::CHILDRENTOO);
							SelectedObject = vml::ObjectManager->Objects[i];
							SelectedObject->SetSelectedToTrue(0);

							// root model is also set as selected

							//	SelectedModel = SelectedObject->GetRootModel();
				
							//	SelectedObject->SetCurrentModel(SelectedObject->GetRootModel());
						}

						ImGui::NextColumn();
						ImGui::Text(vml::ObjectManager->Objects[i]->GetScreenName().c_str());

						ImGui::NextColumn();

					}

					ImGui::Columns(1);

				}

				ImGui::End();

				if (SelectedObject && !CurrentObjectWindowOpen) CurrentObjectWindowOpen = 1;

			}


			// -----------------------------------------------------------
			//

			void ShowOctTreeWindow(vml::octree::OctTree *octree)
			{

				//ImGui::SetNextWindowSize(ImVec2(500, 440), ImGuiCond_FirstUseEver);

				ImGui::SetNextWindowSizeConstraints(ImVec2(190, 180), ImVec2(FLT_MAX, FLT_MAX));

				if (ImGui::Begin("OctTree Window", &OctTreeWindowOpen, ImGuiWindowFlags_None))
				{

					ImGui::Columns(4, "mycolumns");
					ImGui::Separator();
					ImGui::Text("Node #"); ImGui::NextColumn();
					ImGui::Text("Surfaces"); ImGui::NextColumn();
					ImGui::Text("BoundingBoxMin"); ImGui::NextColumn();
					ImGui::Text("BoundingBoxMax"); ImGui::NextColumn();

					ImGui::Separator();
					
					for (int i = 0; i < octree->GetNodesCount(); i++)
					{
						char label[256] = { 0 };

						sprintf_s(label, "%d", i);

						// if mouse is clicked on this item, select it

						if (ImGui::Selectable(label, SelectedOctreeNode == i, ImGuiSelectableFlags_SpanAllColumns))
						{
							vml::ObjectManager->SetAllObjectsSelectedStateToFalse(vml::objects::Object3d::CHILDRENTOO);
							SelectedOctreeNode = i;
							octree->SetCurrentNode(i);
					//		SelectedObject = vml::ObjectManager->Objects[i];
					//		SelectedObject->SetSelectedToTrue(0);

					//		vml::os::Trace("%d\n", SelectedOctreeNode);

						}

						ImGui::NextColumn();
						sprintf_s(label, "%d", octree->GetNodeAt(i)->GetSurfacesCount());
						ImGui::Text(label);

						ImGui::NextColumn();
						sprintf_s(label, "%f , %f , %f", octree->GetNodeAt(i)->GetBoundingBoxMin().x, octree->GetNodeAt(i)->GetBoundingBoxMin().y, octree->GetNodeAt(i)->GetBoundingBoxMin().z);
						ImGui::Text(label);

						ImGui::NextColumn();
						sprintf_s(label, "%f , %f , %f", octree->GetNodeAt(i)->GetBoundingBoxMax().x, octree->GetNodeAt(i)->GetBoundingBoxMax().y, octree->GetNodeAt(i)->GetBoundingBoxMax().z);
						ImGui::Text(label);

						ImGui::NextColumn();


					}
					
					ImGui::Columns(1);

				}
				
				ImGui::End();

//				if (SelectedObject && !CurrentObjectWindowOpen) CurrentObjectWindowOpen = 1;

			}

		public:
			
			// ----------------------------------------------------
			// Dear ImGui 

			void InitDearImGui(GLFWwindow* window)
			{
			
				// Setup Dear ImGui context
				IMGUI_CHECKVERSION();
				ImGui::CreateContext();
				ImGuiIO& io = ImGui::GetIO(); (void)io;
				//io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;     // Enable Keyboard Controls
				//io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;      // Enable Gamepad Controls

				// Setup Dear ImGui style
				ImGui::StyleColorsDark();
				//ImGui::StyleColorsClassic();

				// Setup Platform/Renderer bindings

				ImGui_ImplGlfw_InitForOpenGL(window, true);
				const char* glsl_version = "#version 130";
				ImGui_ImplOpenGL3_Init(glsl_version);

				// sets font

				io.Fonts->Clear();
				Font1 = io.Fonts->AddFontFromFileTTF("c:/vml/content/fonts/droidsans.ttf", 18);
//				Font2 = io.Fonts->AddFontFromFileTTF("c:/vml/content/fonts/monospacetypewriter.ttf", 20);
				Font2 = io.Fonts->AddFontFromFileTTF("c:/vml/content/fonts/anonymouspro.ttf", 18);
				io.Fonts->Build();

				ImGuiStyle *style = &ImGui::GetStyle();

				style->WindowMinSize     = ImVec2(100, 100);
				style->FramePadding      = ImVec2(4, 2);
				style->ItemSpacing       = ImVec2(6, 2);
				style->ItemInnerSpacing  = ImVec2(6, 4);
				style->Alpha			 = 0.95f;
				style->WindowRounding	 = 0.0f;
				style->FrameRounding	 = 0.0f;
				style->IndentSpacing	 = 6.0f;
				style->ItemInnerSpacing	 = ImVec2(2, 4);
				style->ColumnsMinSpacing = 50.0f;
				style->GrabMinSize		 = 14.0f;
				style->GrabRounding		 = 0.0f;
				style->ScrollbarSize	 = 12.0f;
				style->ScrollbarRounding = 0.0f;

//				SetImGuiCinderStyle();
//				CherryTheme();
				VisualStudioStyle();
				
				SelectedObject          = nullptr;
				SelectedMesh            = nullptr;
				SelectedModel           = nullptr;
				ObjectWindowOpen        = false;
				CurrentObjectWindowOpen = false;
				OctTreeWindowOpen		= true;
				SelectedOctreeNode		=-1;

//				NewIconID      = imgLoader.ImImpl_LoadTexture("icons\\new.png", 0, false, false, false, false, false);
//				OpenIconID     = imgLoader.ImImpl_LoadTexture("icons\\open.png", 0, false, false, false, false, false);
//				SaveIconID     = imgLoader.ImImpl_LoadTexture("icons\\save.png", 0, false, false, false, false, false);
//				LockIconID     = imgLoader.ImImpl_LoadTexture("icons\\lock.png", 0, false, false, false, false, false);
//				UnlockIconID   = imgLoader.ImImpl_LoadTexture("icons\\unlock.png", 0, false, false, false, false, false);
//				SelectIconID   = imgLoader.ImImpl_LoadTexture("icons\\select.png", 0, false, false, false, false, false);
//				UnSelectIconID = imgLoader.ImImpl_LoadTexture("icons\\unselect.png", 0, false, false, false, false, false);
//				MoveIconID	   = imgLoader.ImImpl_LoadTexture("icons\\move.png", 0, false, false, false, false, false);

			}

			// -----------------------------------------------------------
			//
			
			void UpdateMeshDataBase()
			{
				MDBase.UpdateMeshDataBase();
			}
			
			// -----------------------------------------------------------
			//

			bool IsMouseOnWidget()
			{
				ImGuiIO& io = ImGui::GetIO();
				return io.WantCaptureMouse;
			}
			
			// -----------------------------------------------------------
			//

			void CloseDearImGui()
			{
				ImGui_ImplOpenGL3_Shutdown();
				ImGui_ImplGlfw_Shutdown();
				ImGui::DestroyContext();
			}
			
			// -----------------------------------------------------------
			//

			void BeginGui()
			{
				ImGui_ImplOpenGL3_NewFrame();
				ImGui_ImplGlfw_NewFrame();
				ImGui::NewFrame();
			}

			// -----------------------------------------------------------
			//

			void EndGui()
			{
				ImGui::End();
				ImGui::Render();
				ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
			}
			
			// ----------------------------------------------------
			//
			
			void ShowMainMenuBar()
			{
				
				if (ImGui::BeginMainMenuBar())
				{
					if (ImGui::BeginMenu("Objects"))
					{
					//	ShowObjectsMenu();

						ImGui::EndMenu();
					}
					if (ImGui::BeginMenu("Windows"))
					{
					
					//	ShowWindowsMenu();
						
						ImGui::EndMenu();
					}
			
					ImGui::EndMainMenuBar();
				}
			
			}

			// -----------------------------------------------------------
			//

			void ShowGui(const vml::GLApplication &window,vml::views::View* view,vml::octree::OctTree *octree)
			{
				
				//ImGui::ShowDemoWindow();return;
				
			//	ShowMainMenuBar();
				
				if (ObjectWindowOpen)			ShowObjectWindow();
				if (CurrentObjectWindowOpen )	ShowCurrentObjectWindow(SelectedObject); 
				if (!CurrentObjectWindowOpen)	SelectedObject = nullptr;
				if (OctTreeWindowOpen)			ShowOctTreeWindow(octree);

			}
		
			
			void SetGameProjectDir(const std::string& gamepath)
			{
				GameProjectDir=gamepath;
				std::string filepath = vml::Paths.GetDir("meshes\\") + GameProjectDir;
				filepath = vml::strings::StringUtils::Replace(filepath, "\\", "/");
			}
			
			// ----------------------------------------------------
			// ctor / dtor

			DearImGUI()
			{
				
				SelectedObject	   = nullptr;
				SelectedMesh	   = nullptr;
				SelectedModel	   = nullptr;
				SelectedOctreeNode = -1;
				Font1			   = nullptr;
				Font2			   = nullptr;

				MouseDragState	 = false;
				MouseMoveState	 = false;
				OldMouseX		 = -1;
				OldMouseY		 = -1;

				ObjectWindowOpen        = false;
				OctTreeWindowOpen       = false;
				CurrentObjectWindowOpen = false;

//				NewIconID								    =  0;
//				OpenIconID									=  0;
//				SaveIconID									=  0;
//				LockIconID								    =  0;
//				UnlockIconID							    =  0;
//				SelectIconID								=  0;
//				UnSelectIconID						        =  0;
//				MoveIconID									=  0;
				
			}

			~DearImGUI()
			{
			}

	};
}


