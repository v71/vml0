#pragma once

class SystemGUIWindow
{

	public:

		bool SystemWindowOpen;

		// -----------------------------------------------------------
		//

		void ShowSystemWindow()
		{
			ImGui::SetNextWindowSize(ImVec2(500, 440), ImGuiCond_FirstUseEver);

			if (ImGui::Begin("Host System Window", &SystemWindowOpen, ImGuiWindowFlags_None))
			{

				ImVec4 TextCol0 = ImVec4(1, 1, 0, 1);

				if (ImGui::CollapsingHeader("Host System Specs"))
				{
					ImGui::Columns(2, "mycolumns");
					ImGui::Separator();
					ImGui::Text("Features"); ImGui::NextColumn();
					ImGui::Text("Description"); ImGui::NextColumn();
					ImGui::Separator();
					ImGui::Text("Vendor");
					ImGui::NextColumn();
					ImGui::TextColored(TextCol0, "%s", vml::SystemInfo.GetCpuVendorString().c_str());
					ImGui::NextColumn();
					ImGui::Text("CodeName");
					ImGui::NextColumn();
					ImGui::TextColored(TextCol0, "%s", vml::SystemInfo.GetCpuCodeNameString().c_str());
					ImGui::NextColumn();
					ImGui::Text("Brand");
					ImGui::NextColumn();
					ImGui::TextColored(TextCol0, "%s", vml::SystemInfo.GetCpuBrandString().c_str());
					ImGui::NextColumn();
					ImGui::Text("VendorId");
					ImGui::NextColumn();
					ImGui::TextColored(TextCol0, "%s", vml::strings::StringConverter::FromIntToString(vml::SystemInfo.GetVendorId()).c_str());
					ImGui::NextColumn();
					ImGui::Text("CodeName");
					ImGui::NextColumn();
					ImGui::TextColored(TextCol0, "%s", vml::strings::StringConverter::FromIntToString(vml::SystemInfo.GetCodeNameId()).c_str());
					ImGui::NextColumn();
					ImGui::Text("Stepping");
					ImGui::NextColumn();
					ImGui::TextColored(TextCol0, "%s", vml::strings::StringConverter::FromIntToString(vml::SystemInfo.GetStepping()).c_str());
					ImGui::NextColumn();
					ImGui::Text("Family");
					ImGui::NextColumn();
					ImGui::TextColored(TextCol0, "%s", vml::strings::StringConverter::FromIntToString(vml::SystemInfo.GetFamily()).c_str());
					ImGui::NextColumn();
					ImGui::Text("Model");
					ImGui::NextColumn();
					ImGui::TextColored(TextCol0, "%s", vml::strings::StringConverter::FromIntToString(vml::SystemInfo.GetModel()).c_str());
					ImGui::NextColumn();
					ImGui::Text("CPUMaxFunction");
					ImGui::NextColumn();
					ImGui::TextColored(TextCol0, "%s", vml::strings::StringConverter::FromIntToString(vml::SystemInfo.GetCPUIdMaxFunction()).c_str());
					ImGui::NextColumn();
					ImGui::Text("Processr Type");
					ImGui::NextColumn();
					ImGui::TextColored(TextCol0, "%s", vml::strings::StringConverter::FromIntToString(vml::SystemInfo.GetProcessorType()).c_str());
					ImGui::NextColumn();
					ImGui::Text("Extended Model");
					ImGui::NextColumn();
					ImGui::TextColored(TextCol0, "%s", vml::strings::StringConverter::FromIntToString(vml::SystemInfo.GetExtendedModel()).c_str());
					ImGui::NextColumn();
					ImGui::Text("Extended Family");
					ImGui::NextColumn();
					ImGui::TextColored(TextCol0, "%s", vml::strings::StringConverter::FromIntToString(vml::SystemInfo.GetExtendedFamily()).c_str());
					ImGui::NextColumn();
					ImGui::Text("Brand Index");
					ImGui::NextColumn();
					ImGui::TextColored(TextCol0, "%s", vml::strings::StringConverter::FromIntToString(vml::SystemInfo.GetBrandIndex()).c_str());
					ImGui::NextColumn();
					ImGui::Text("ClFlush Cache line size");
					ImGui::NextColumn();
					ImGui::TextColored(TextCol0, "%s", vml::strings::StringConverter::FromIntToString(vml::SystemInfo.GetCLFLUSHCacheLineSize()).c_str());
					ImGui::NextColumn();
					ImGui::Text("API Physical ID");
					ImGui::NextColumn();
					ImGui::TextColored(TextCol0, "%s", vml::strings::StringConverter::FromIntToString(vml::SystemInfo.GetAPICPhysicalID()).c_str());
					ImGui::NextColumn();
					ImGui::Text("Cache line size");
					ImGui::NextColumn();
					ImGui::TextColored(TextCol0, "%s", vml::strings::StringConverter::FromIntToString(vml::SystemInfo.GetCacheLineSize()).c_str());
					ImGui::NextColumn();
					ImGui::Text("L2 Associativity");
					ImGui::NextColumn();
					ImGui::TextColored(TextCol0, "%s", vml::strings::StringConverter::FromIntToString(vml::SystemInfo.GetL2Associativity()).c_str());
					ImGui::NextColumn();
					ImGui::Text("Cache size");
					ImGui::NextColumn();
					ImGui::TextColored(TextCol0, "%s", vml::strings::StringConverter::FromIntToString(vml::SystemInfo.GetCacheSize()).c_str());
					ImGui::NextColumn();
					ImGui::Text("Physical address");
					ImGui::NextColumn();
					ImGui::TextColored(TextCol0, "%s", vml::strings::StringConverter::FromIntToString(vml::SystemInfo.GetPhysicalAddress()).c_str());
					ImGui::NextColumn();
					ImGui::Text("Virtual address");
					ImGui::NextColumn();
					ImGui::TextColored(TextCol0, "%s", vml::strings::StringConverter::FromIntToString(vml::SystemInfo.GetVirtualAddress()).c_str());
					ImGui::NextColumn();
					ImGui::Text("Logical processor(s) number");
					ImGui::NextColumn();
					ImGui::TextColored(TextCol0, "%s", vml::strings::StringConverter::FromIntToString(vml::SystemInfo.GetLogicalProcessorsNumber()).c_str());
					ImGui::Columns(1);
					ImGui::Separator();
				}

				if (ImGui::CollapsingHeader("Host System Directories"))
				{
					ImGui::Columns(2, "mycolumns");
					ImGui::Separator();
					ImGui::Text("Directory"); ImGui::NextColumn();
					ImGui::Text("Path"); ImGui::NextColumn();
					ImGui::Separator();
					ImGui::Text("Main Drive");
					ImGui::NextColumn();
					ImGui::TextColored(TextCol0, "%s", vml::Paths.GetMainDrive().c_str());
					ImGui::NextColumn();
					ImGui::Text("Main Directory");
					ImGui::NextColumn();
					ImGui::TextColored(TextCol0, "%s", (vml::Paths.GetMainDrive() + vml::Paths.GetMainPath()).c_str());
					ImGui::NextColumn();
					ImGui::Text("Fonts Directory");
					ImGui::NextColumn();
					ImGui::TextColored(TextCol0, "%s", vml::Paths.GetDir("fonts\\").c_str());
					ImGui::NextColumn();
					ImGui::Text("Views Directory");
					ImGui::NextColumn();
					ImGui::TextColored(TextCol0, "%s", vml::Paths.GetDir("views\\").c_str());
					ImGui::NextColumn();
					ImGui::Text("Mesh Directory");
					ImGui::NextColumn();
					ImGui::TextColored(TextCol0, "%s", vml::Paths.GetDir("meshes\\").c_str());
					ImGui::NextColumn();
                    ImGui::Text("Shaders Directory");
					ImGui::NextColumn();
					ImGui::TextColored(TextCol0, "%s", vml::Paths.GetDir("shaders\\").c_str());
					ImGui::NextColumn();
					ImGui::Text("Materials Directory");
					ImGui::NextColumn();
					ImGui::TextColored(TextCol0, "%s", vml::Paths.GetDir("materials\\").c_str());
					ImGui::NextColumn();
					ImGui::Text("Textures Directory");
					ImGui::NextColumn();
					ImGui::TextColored(TextCol0, "%s", vml::Paths.GetDir("textures\\").c_str());
					ImGui::Columns(1);
					ImGui::Separator();
				}

				if (ImGui::CollapsingHeader("Host Graphics API"))
				{
					ImGui::Columns(2, "mycolumns");
					ImGui::Separator();
					ImGui::Text("API"); ImGui::NextColumn();
					ImGui::Text("Version"); ImGui::NextColumn();
					ImGui::Separator();
					ImGui::Text("OpenGl Version");
					ImGui::NextColumn();
					ImGui::TextColored(TextCol0, "%s", vml::GlWindow.GetGlFallBackVersionString().c_str());
					ImGui::Columns(1);
					ImGui::Separator();
				}

			}

			ImGui::End();

		}

		// -----------------------------------------------------------------
		// ctro / dtor

		SystemGUIWindow()
		{
			SystemWindowOpen = false;
		}

		~SystemGUIWindow()
		{}

};

