#pragma once

/////////////////////////////////////////////////////////////////////////////////////////////////////////////

namespace fa2040
{

	////////////////////////////////////////////////////////////////////////////////////
	//

	class QuadTreeNode
	{

		public:

			QuadTreeNode *Parent;
			QuadTreeNode *Child[4];
			int		      Level;
			glm::vec3     BoundingBoxMin;
			glm::vec3     BoundingBoxMax;
			glm::vec3	  AlignedBoundingBox[2];
			glm::vec3     BoundingBoxCenter;
			glm::vec3     BoundingBoxExtents;
			glm::vec3     BoundingBoxHalfExtents;
			bool		  Leaf;
			int			  Id;
			int			  Visible;

			// -------------------------------------------------------
			// 

			bool IsLeaf() const { return Leaf; }
			int  GetId() const { return Id; }
			int  GetLevel() const { return Level; }

			// -------------------------------------------------------
			// ctor / dtor

			QuadTreeNode(QuadTreeNode *parent, const glm::vec3 &bmin, const glm::vec3 &bmax)
			{
				Parent   =  parent;
				Child[0] =  nullptr;
				Child[1] =  nullptr;
				Child[2] =  nullptr;
				Child[3] =  nullptr;
				Id       = -1;
				Leaf     =  false;
				Visible  =  0;
				Level    =  0;
				if (parent)
					Level = parent->Level + 1;
				BoundingBoxMin         = bmin;
				BoundingBoxMax         = bmax;
				AlignedBoundingBox[0]  = bmin;
				AlignedBoundingBox[1]  = bmax;
				BoundingBoxCenter      = (AlignedBoundingBox[1] + AlignedBoundingBox[0])*0.5f;
				BoundingBoxExtents     = (AlignedBoundingBox[1] - AlignedBoundingBox[0]);
				BoundingBoxHalfExtents = BoundingBoxExtents * 0.5f;
			}

			~QuadTreeNode()
			{}

	};

	//////////////////////////////////////////////////////////////////////////////////////
	// ocean rendeirng class

	class Ocean
	{
		private:

			// -------------------------------------------------------
			// sea patch member variables

			unsigned int				   VAO;
			unsigned int				   VBO;
			unsigned int				   EBO;
			unsigned int				   PerlinTexId;
			unsigned int				   SkyTexId;
			glm::vec2					   PerlinOffset;
			std::vector<glm::vec3>		   OceanColors;
			glm::vec4					   UVParams;
			glm::mat4					   M;
			GLuint						   MLoc;
			GLuint						   VPLoc;
			GLuint						   PerlinOffsetLoc;
			GLuint						   EyePosLoc;
			GLuint						   OceanColorLoc;
			GLuint						   SunColorLoc;
			GLuint						   SunDirLoc;
			GLint						   UVParamsLoc;
			glm::vec3					   VertexArray[4];
			vml::shaders::GlShaderProgram *ShaderProgram;
			vml::textures::Texture		  *Texture;
			glm::vec3					   Normal;
			int							   CurrentColor;

			// ----------------------------------------------------------------------------
			// quad tree member variables
			
			QuadTreeNode				  *Root;
			QuadTreeNode				 **Stack;
			QuadTreeNode				 **RenderedNodes;
			std::vector<QuadTreeNode*>	   Nodes;
			int							   MaxLevel;
			int 		 				   StackCounter;
			int							   RenderedNodesCount;
			int							   LeafNodesCount;
			int							   SquaresCount;

			//----------------------------------------------------------------------------
			//

			void LoadShader()
			{
				// load shader

				ShaderProgram = vml::ShaderStore->Load("fa2040\\ocean.shd");

				ShaderProgram->Use();

				GLuint id = ShaderProgram->GetID();

				MLoc            = glGetUniformLocation(id, "matLocal");
				VPLoc           = glGetUniformLocation(id, "matViewProj");
				PerlinOffsetLoc = glGetUniformLocation(id, "perlinOffset");
				EyePosLoc       = glGetUniformLocation(id, "eyePos");
				OceanColorLoc   = glGetUniformLocation(id, "oceanColor");
				UVParamsLoc     = glGetUniformLocation(id, "uvParams");
				SunColorLoc     = glGetUniformLocation(id, "sunColor");
				SunDirLoc       = glGetUniformLocation(id, "sunDir");

				ShaderProgram->UnUse();

			}

			//----------------------------------------------------------------------------
			// Build plane

			void LoadPlane()
			{

				VertexArray[0] = glm::vec3( -0.5f, 0.0f,  0.5f);
				VertexArray[1] = glm::vec3(  0.5f, 0.0f,  0.5f);
				VertexArray[2] = glm::vec3( -0.5f, 0.0f, -0.5f);
				VertexArray[3] = glm::vec3(  0.5f, 0.0f, -0.5f);
				
				// compute normals

				Normal = glm::vec3(0, 1, 0);

				unsigned int indices[6];

				indices[0] = 0;
				indices[1] = 1;
				indices[2] = 2;
				indices[3] = 1;
				indices[4] = 3;
				indices[5] = 2;

				glGenVertexArrays(1, &VAO);
				glGenBuffers(1, &VBO);
				glGenBuffers(1, &EBO);
				glBindVertexArray(VAO);
				glBindBuffer(GL_ARRAY_BUFFER, VBO);
				glBufferData(GL_ARRAY_BUFFER, 4 * sizeof(glm::vec3), &VertexArray[0], GL_STATIC_DRAW);
				glEnableVertexAttribArray(0);
				glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(glm::vec3), (void*)0);
				glBindVertexArray(0);
				glBindVertexArray(VAO);
				glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
				glBufferData(GL_ELEMENT_ARRAY_BUFFER, 6 * sizeof(unsigned int), &indices[0], GL_STATIC_DRAW);
				glBindVertexArray(0);

			}

			// ----------------------------------------------------------
			//

			void LoadTextures()
			{
				int width;
				int height;
				int nrChannels;
				unsigned char *data;
				std::string textfilename;

				// load textures

				Texture = vml::TextureStore->Load("fa2040\\sea\\sea7\\perlin6.jpg");

				PerlinTexId = Texture->GetID();

				// load cube maps

				std::string path = vml::Paths.GetDir("textures\\") + "fa2040\\";

				std::string faces[6];
				
				faces[0] = path + "sea\\sea7\\sea10.jpg";
				faces[1] = path + "sea\\sea7\\sea10.jpg";
				faces[2] = path + "sea\\sea7\\sea10.jpg";
				faces[3] = path + "sea\\sea7\\sea10.jpg";
				faces[4] = path + "sea\\sea7\\sea10.jpg";
				faces[5] = path + "sea\\sea7\\sea10.jpg";

				// generate */6 textures for cube mapping

				glGenTextures(1, &SkyTexId);

				glBindTexture(GL_TEXTURE_CUBE_MAP, SkyTexId);

				// load first face image

				textfilename = vml::strings::StringUtils::TrimAndLower(faces[0]);
				data = stbi_load(textfilename.c_str(), &width, &height, &nrChannels, 0);
				if (data) glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + 0, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
					else vml::os::Error("Cubemap texture failed to load %s", faces[0].c_str());
				stbi_image_free(data);

				// load second face image

				textfilename = vml::strings::StringUtils::TrimAndLower(faces[1]);
				data = stbi_load(textfilename.c_str(), &width, &height, &nrChannels, 0);
				if (data) glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + 1, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
					else vml::os::Error("Cubemap texture failed to load %s", faces[1].c_str());
				stbi_image_free(data);

				// load third face image

				textfilename = vml::strings::StringUtils::TrimAndLower(faces[2]);
				data = stbi_load(textfilename.c_str(), &width, &height, &nrChannels, 0);
				if (data) glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + 2, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
					else vml::os::Error("Cubemap texture failed to load %s", faces[2].c_str());
				stbi_image_free(data);

				// load forth face image

				textfilename = vml::strings::StringUtils::TrimAndLower(faces[3]);
				data = stbi_load(textfilename.c_str(), &width, &height, &nrChannels, 0);
				if (data) glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + 3, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
					else vml::os::Error("Cubemap texture failed to load %s", faces[3].c_str());
				stbi_image_free(data);

				// load fifth face image

				textfilename = vml::strings::StringUtils::TrimAndLower(faces[4]);
				data = stbi_load(textfilename.c_str(), &width, &height, &nrChannels, 0);
				if (data) glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + 4, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
					else vml::os::Error("Cubemap texture failed to load %s", faces[4].c_str());
				stbi_image_free(data);

				// load sixth face image

				textfilename = vml::strings::StringUtils::TrimAndLower(faces[5]);
				data = stbi_load(textfilename.c_str(), &width, &height, &nrChannels, 0);
				if (data) glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + 5, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
					else vml::os::Error("Cubemap texture failed to load %s", faces[5].c_str());
				stbi_image_free(data);

				// set texture parameters

				glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
				glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
				glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
				glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
				glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
			}

			// -------------------------------------------------------
			//

			void ReleaseAll()
			{
				for (size_t i = 0; i < Nodes.size(); ++i)
					delete (Nodes[i]);
				Nodes.clear();
				Root = nullptr;
				StackCounter = 0;
				if (Stack) { delete[] Stack; Stack = nullptr; }
				LeafNodesCount = 0;
				if (RenderedNodes) { delete[] RenderedNodes; RenderedNodes = nullptr; }
			}

			// -------------------------------------------------------
			//

			void Divide(QuadTreeNode *node)
			{
				if (node->Level >= MaxLevel)
				{
					node->Leaf = true;
					return;
				}

				glm::vec3 point[7];

				point[0] = glm::vec3(node->BoundingBoxMin.x    , node->BoundingBoxCenter.y , node->BoundingBoxMin.z);
				point[1] = glm::vec3(node->BoundingBoxCenter.x , node->BoundingBoxCenter.y , node->BoundingBoxCenter.z);
				point[2] = glm::vec3(node->BoundingBoxCenter.x , node->BoundingBoxCenter.y , node->BoundingBoxMin.z);
				point[3] = glm::vec3(node->BoundingBoxMax.x    , node->BoundingBoxCenter.y , node->BoundingBoxCenter.z);
				point[4] = glm::vec3(node->BoundingBoxMin.x    , node->BoundingBoxCenter.y , node->BoundingBoxCenter.z);
				point[5] = glm::vec3(node->BoundingBoxCenter.x , node->BoundingBoxCenter.y , node->BoundingBoxMax.z);
				point[6] = glm::vec3(node->BoundingBoxMax.x    , node->BoundingBoxCenter.y , node->BoundingBoxMax.z);

				node->Child[0] = new QuadTreeNode(node, point[0], point[1]);
				node->Child[1] = new QuadTreeNode(node, point[2], point[3]);
				node->Child[2] = new QuadTreeNode(node, point[4], point[5]);
				node->Child[3] = new QuadTreeNode(node, point[1], point[6]);

				Nodes.emplace_back(node->Child[0]);
				Nodes.emplace_back(node->Child[1]);
				Nodes.emplace_back(node->Child[2]);
				Nodes.emplace_back(node->Child[3]);

				Divide(node->Child[0]);
				Divide(node->Child[1]);
				Divide(node->Child[2]);
				Divide(node->Child[3]);

			}
			
		public:

			// ----------------------------------------------------------
			//

			float		   Damping;
			glm::vec2	   WindDir;
			glm::vec3	   SunColor;
			glm::vec3	   SunDir;
			glm::vec3	   Scale;
			glm::vec3	   Position;

			// -------------------------------------------------------
			//

			void TraverseTree(vml::views::View *view)
			{
				// reset visible flag for all nodes

				for (size_t i = 0; i < Nodes.size(); ++i)
				{
					Nodes[i]->Visible = 0;

					Nodes[i]->AlignedBoundingBox[0]  = Nodes[i]->BoundingBoxMin  + Position;
					Nodes[i]->AlignedBoundingBox[1]  = Nodes[i]->BoundingBoxMax  + Position;
					Nodes[i]->BoundingBoxCenter      = (Nodes[i]->AlignedBoundingBox[1] + Nodes[i]->AlignedBoundingBox[0])*0.5f;
					Nodes[i]->BoundingBoxExtents     = (Nodes[i]->AlignedBoundingBox[1] - Nodes[i]->AlignedBoundingBox[0]);
					Nodes[i]->BoundingBoxHalfExtents = Nodes[i]->BoundingBoxExtents * 0.5f;

				}
				
				// iterative breadth first tree traversing

				Stack[0] = Root;

				StackCounter = 0;

				RenderedNodesCount = 0;

				int result = vml::views::frustum3d::TestAABBox(view->GetFrustumPlanes(), Root->BoundingBoxCenter, Root->BoundingBoxHalfExtents);

			//	if (result == 1) vml::DebugRender.DrawAABBox(Root->BoundingBoxMin, Root->BoundingBoxMax, vml::colors::Green, view, true);
			//	if (result == 2) vml::DebugRender.DrawAABBox(Root->BoundingBoxMin, Root->BoundingBoxMax, vml::colors::Red, view, true);

				Stack[0]->Visible = result;

				if (result == 0) return;

				QuadTreeNode *child[4];

				StackCounter = 1;

				Stack[0]->Visible = result;

				for (size_t i = 0; i < StackCounter; ++i)
				{

					child[0] = Stack[i]->Child[0];
					child[1] = Stack[i]->Child[1];
					child[2] = Stack[i]->Child[2];
					child[3] = Stack[i]->Child[3];

					if (child[0])
					{

						result = vml::views::frustum3d::TestAABBox(view->GetFrustumPlanes(), child[0]->BoundingBoxCenter, child[0]->BoundingBoxHalfExtents);

					//	if (result == 1) vml::DebugRender.DrawAABBox(child[0]->BoundingBoxMin, child[0]->BoundingBoxMax, vml::colors::Green, view, true);
					//	if (result == 2) vml::DebugRender.DrawAABBox(child[0]->BoundingBoxMin, child[0]->BoundingBoxMax, vml::colors::Red, view, true);

						if (result != 0)
						{

							Stack[StackCounter++] = child[0];

							if (child[0]->Leaf)
							{
					
								child[0]->Visible = result;
								
								RenderedNodes[RenderedNodesCount++] = child[0];

							}

						}

					}

					if (child[1])
					{

						result = vml::views::frustum3d::TestAABBox(view->GetFrustumPlanes(), child[1]->BoundingBoxCenter, child[1]->BoundingBoxHalfExtents);

					//	if (result == 1) vml::DebugRender.DrawAABBox(child[1]->BoundingBoxMin, child[1]->BoundingBoxMax, vml::colors::Green, view, true);
					//	if (result == 2) vml::DebugRender.DrawAABBox(child[1]->BoundingBoxMin, child[1]->BoundingBoxMax, vml::colors::Red, view, true);

						if (result != 0)
						{

							Stack[StackCounter++] = child[1];

							if (child[1]->Leaf)
							{
					
								child[1]->Visible = result;
								
								RenderedNodes[RenderedNodesCount++] = child[1];

							}

						}

					}

					if (child[2])
					{

						result = vml::views::frustum3d::TestAABBox(view->GetFrustumPlanes(), child[2]->BoundingBoxCenter, child[2]->BoundingBoxHalfExtents);

					//	if (result == 1) vml::DebugRender.DrawAABBox(child[2]->BoundingBoxMin, child[2]->BoundingBoxMax, vml::colors::Green, view, true);
					//	if (result == 2) vml::DebugRender.DrawAABBox(child[2]->BoundingBoxMin, child[2]->BoundingBoxMax, vml::colors::Red, view, true);

						if (result != 0)
						{

							Stack[StackCounter++] = child[2];

							if (child[2]->Leaf)
							{
			
								child[2]->Visible = result;
								
								RenderedNodes[RenderedNodesCount++] = child[2];

							}

						}

					}

					if (child[3])
					{

						result = vml::views::frustum3d::TestAABBox(view->GetFrustumPlanes(), child[3]->BoundingBoxCenter, child[3]->BoundingBoxHalfExtents);

					//	if (result == 1) vml::DebugRender.DrawAABBox(child[3]->BoundingBoxMin, child[3]->BoundingBoxMax, vml::colors::Green, view, true);
					//	if (result == 2) vml::DebugRender.DrawAABBox(child[3]->BoundingBoxMin, child[3]->BoundingBoxMax, vml::colors::Red, view, true);

						if (result != 0)
						{

							Stack[StackCounter++] = child[3];

							if (child[3]->Leaf)
							{
		
								child[3]->Visible = result;
								
								RenderedNodes[RenderedNodesCount++] = child[3];

							}

						}

					}

				}

			}

			// -------------------------------------------------------
			//

			void Go(int recursionlevel)
			{
				
				ReleaseAll();

				if (recursionlevel <= 0) recursionlevel = 1;

				MaxLevel = recursionlevel;
			
				SquaresCount = pow(2, MaxLevel);

				glm::vec3 bmin = glm::vec3(-Scale.x / 2, 0, -Scale.z / 2);
				glm::vec3 bmax = glm::vec3( Scale.x / 2, 0,  Scale.z / 2);

				// recursively build the quadtree

				Root = new QuadTreeNode(nullptr, bmin, bmax);

				Nodes.emplace_back(Root);

				// create tree

				Divide(Root);

				// alloctae stack memory

				Stack = new QuadTreeNode *[Nodes.size()];

				// allocate enough memory to store rendered nodes

				LeafNodesCount = 0;

				for (size_t i = 0; i < Nodes.size(); ++i)
				{
					if (Nodes[i]->IsLeaf())
					{
						Nodes[i]->Id = LeafNodesCount;
						++LeafNodesCount;
					}
				}

				// allocate rendered nodes

				RenderedNodes = new QuadTreeNode *[LeafNodesCount];
				
			}

			// ----------------------------------------------------------
			//

			void GetNextColor()
			{
				CurrentColor++;
				if (CurrentColor >= 5) CurrentColor = 5;
			}

			void GetPrevColor()
			{
				CurrentColor--;
				if (CurrentColor <= 0) CurrentColor = 0;
			}

			int GetCurrentColor()
			{
				return CurrentColor;
			}

			void SetCurrentColor(int col)
			{
				if (col <= 0) col = 0;
				if (col >= 5) col = 5;
				CurrentColor = col;
			}

			// get number of rendered nodes

			unsigned int GetRenderedNodesCount() const
			{
				return RenderedNodesCount;
			}

			unsigned int GetSquaresCount() const 
			{
				return SquaresCount; 
			}

			QuadTreeNode *GetNode(int i)
			{
				return Stack[i];
			}

			float GetRenderedNodesRatio()
			{
				return 100.0f*(float)RenderedNodesCount/(float)LeafNodesCount;
			}

			unsigned int GetLeafNodesCount() const
			{
				return LeafNodesCount;
			}

			const glm::vec3 GetBoundingBoxMin() const { return Root->AlignedBoundingBox[0]; }
			const glm::vec3 GetBoundingBoxMax() const { return Root->AlignedBoundingBox[1]; }
			const glm::vec3 GetBoundingBoxExtents() const { return Root->BoundingBoxExtents; }

			// ----------------------------------------------------------
			//

			void Update(float currentframe)
			{
				float dt = currentframe * Damping;
				PerlinOffset[0] = -WindDir[0] * dt;
				PerlinOffset[1] = -WindDir[1] * dt;
			}

			// ----------------------------------------------------------
			// 

			void DrawTree(vml::views::View *view)
			{
				ShaderProgram->Use();

				glUniformMatrix4fv(VPLoc, 1, GL_FALSE, &view->GetViewProjection()[0][0]);
				glUniform2fv(PerlinOffsetLoc, 1, &PerlinOffset[0]);
				glUniform3fv(EyePosLoc, 1, &view->Position[0]);
				glUniform3fv(OceanColorLoc, 1, &OceanColors[CurrentColor][0]);
				glUniform4fv(UVParamsLoc, 1, &UVParams[0]);
				glUniform3fv(SunColorLoc, 1, &SunColor[0]);
				glUniform3fv(SunDirLoc, 1, &SunDir[0]);

				glActiveTexture(GL_TEXTURE1);
				glBindTexture(GL_TEXTURE_2D, PerlinTexId);

				glActiveTexture(GL_TEXTURE2);
				glBindTexture(GL_TEXTURE_CUBE_MAP, SkyTexId);

				glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

				float *matrix = glm::value_ptr(M);

				for (size_t i = 0; i < RenderedNodesCount; ++i)
				{
					
					QuadTreeNode* node = RenderedNodes[i];

					matrix[ 0] = node->BoundingBoxExtents.x;
					matrix[ 1] = 0;
					matrix[ 2] = 0;
					matrix[ 3] = 0;

					matrix[ 4] = 0;
					matrix[ 5] = node->BoundingBoxExtents.y;
					matrix[ 6] = 0;
					matrix[ 7] = 0;
					
					matrix[ 8] = 0;
					matrix[ 9] = 0;
					matrix[10] = node->BoundingBoxExtents.z;
					matrix[11] = 0;
					
					matrix[12] = node->BoundingBoxCenter.x;
					matrix[13] = node->BoundingBoxCenter.y;
					matrix[14] = node->BoundingBoxCenter.z;
					matrix[15] = 1;

					glUniformMatrix4fv(MLoc, 1, GL_FALSE, &M[0][0]);

					glBindVertexArray(VAO);
						glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
					glBindVertexArray(0);

				}

				glActiveTexture(GL_TEXTURE0);

				ShaderProgram->UnUse();

			}

			// ----------------------------------------------------------
			// 

			void DrawDebugTree(vml::views::View *view)
			{
				for (size_t i = 0; i < RenderedNodesCount; ++i)
				{
					vml::DebugRender.DrawAABBox(view,RenderedNodes[i]->AlignedBoundingBox[0], RenderedNodes[i]->AlignedBoundingBox[1], vml::colors::Black, true);
				}
			}

			// ----------------------------------------------------------
			// ctor / dtor

			Ocean()
			{
				PerlinOffset		   = glm::vec2(0, 0);
				WindDir			       = glm::vec2(-0.2f, +0.0f);
				UVParams			   = glm::vec4(1.0 / 20, 1.0 / 512.0, -128.0, -128.0);
				M					   = glm::mat4(1);
				Damping				   = 0.05f;
				SunColor			   = glm::vec3(1.5, 1.5, 1.5);
				SunDir				   = glm::vec3(0, 1.0, -0.8);
				Scale				   = glm::vec3(1,1,1)*5000.0f;
				Position			   = glm::vec3(0, 0, 0);

				CurrentColor		   = 0;

				Root				   = nullptr;
				Stack				   = nullptr;
				RenderedNodes		   = nullptr;
				MaxLevel			   = 1;
				StackCounter		   = 0;
				RenderedNodesCount	   = 0;
				LeafNodesCount		   = 0;
				SquaresCount		   = 0;

				float dark = 0.025f;

				OceanColors = {
								  glm::vec3(0.0056f - dark, 0.0194f - dark, 0.0331f - dark),		// deep blue
								  glm::vec3(0.1812f, 0.4678f, 0.5520f),								// carribbean
								  glm::vec3(0.0000f, 0.2307f, 0.3613f),								// light blue
								  glm::vec3(0.2122f, 0.6105f, 1.0000f),								// whatever...
								  glm::vec3(0.0123f, 0.3613f, 0.6867f),	
								  glm::vec3(0.0000f, 0.0999f, 0.4508f),
								  glm::vec3(0.0000f, 0.0331f, 0.1329f),
								  glm::vec3(0.0000f, 0.0103f, 0.0331f),
								  glm::vec3(1.0000f, 0.3000f, 0.0000f)
							};

				// Build plane

				LoadPlane();

				// load shaders and textures

				LoadShader();

				// load textrues

				LoadTextures();

			}

			~Ocean()
			{
				glDeleteVertexArrays(1, &VAO);
				glDeleteTextures(1, &SkyTexId);
			
				ReleaseAll();
			}

	};

}

