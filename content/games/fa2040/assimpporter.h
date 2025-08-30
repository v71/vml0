// assimp include files. These three are usually needed.

#include <vml\libs\assimp\cimport.h>
#include <vml\libs\assimp\scene.h>
#include <vml\libs\assimp\postprocess.h>

////////////////////////////////////////////////////////////////////////////////////////

#define aisgl_min(x,y) (x<y?x:y)
#define aisgl_max(x,y) (y>x?y:x)

class CModelImporter3d
{
	
			// -----------------------------------------------------------------------
			// compute scene bounding box

			void get_bounding_box_for_node ( const struct aiScene* scene,
											 const struct aiNode* nd, 
											 aiVector3D* min, 
											 aiVector3D* max, 
											 aiMatrix4x4* trafo )
			{
				aiMatrix4x4 prev;
				unsigned int n = 0, t;

				prev = *trafo;

				aiMultiplyMatrix4(trafo,&nd->mTransformation);

				for (; n < nd->mNumMeshes; ++n)
				{
					const struct aiMesh* mesh = scene->mMeshes[nd->mMeshes[n]];

					for (t = 0; t < mesh->mNumVertices; ++t) 
					{

						aiVector3D tmp = mesh->mVertices[t];
			
						aiTransformVecByMatrix4(&tmp,trafo);

						min->x = aisgl_min(min->x,tmp.x);
						min->y = aisgl_min(min->y,tmp.y);
						min->z = aisgl_min(min->z,tmp.z);

						max->x = aisgl_max(max->x,tmp.x);
						max->y = aisgl_max(max->y,tmp.y);
						max->z = aisgl_max(max->z,tmp.z);
					}
				}

				for (n = 0; n < nd->mNumChildren; ++n)
				{
					get_bounding_box_for_node(scene,nd->mChildren[n],min,max,trafo);
				}

				*trafo = prev;
			}

			// -----------------------------------------------------------------------
			// compute scene bounding box

			void get_bounding_box ( const struct aiScene* scene,aiVector3D* min, aiVector3D* max)
			{
				aiMatrix4x4 trafo;
				aiIdentityMatrix4(&trafo);
				min->x = min->y = min->z =  1e10f;
				max->x = max->y = max->z = -1e10f;
				get_bounding_box_for_node(scene,scene->mRootNode,min,max,&trafo);
			}

			// -----------------------------------------------------------------------
			// load opengl texture

			bool LoadGLTextures(const aiScene* scene , const std::string &path,std::vector< std::string > &texturefilename )
			{
 
				// scan scene's materials for textures 

				aiString filename;

				aiReturn texFound;
	
				for (unsigned int m=0; m<scene->mNumMaterials; ++m)
				{
	
					int texIndex = 0;
		
					texFound= scene->mMaterials[m]->GetTexture(aiTextureType_DIFFUSE, texIndex, &filename );
		
					while (texFound == AI_SUCCESS) 
					{
		
						//  fill map with textures, OpenGL image ids set to 0
			
						texturefilename.push_back ( path+filename.C_Str() );

						// more textures?
		
						texIndex++;

						texFound = scene->mMaterials[m]->GetTexture(aiTextureType_DIFFUSE, texIndex, &filename);
		
					}
		
				}

				return true;
			}

			////////////////////////////////////////////////////////////////////////////////////


		public:

			// -----------------------------------------------------------------------
			// import model from various file formats, thanks to assimp

			void Import( const std::string &filename,
						 const glm::vec3 &Rot=glm::vec3(0,0,0),
						 const glm::vec3 &Scale=glm::vec3(1,1,1))
			{
				const struct aiScene* scene;
				unsigned int vertices;
				unsigned int surfaces;
				aiString name;
				aiVector3D min,max;
				struct aiLogStream stream;
				aiVector3D scene_min, scene_max;
				float scaleFactor;

				// get a handle to the predefined STDOUT log stream and attach
				// it to the logging system. It remains active for all further
				// calls to aiImportFile(Ex) and aiApplyPostProcessing.
	
				stream = aiGetPredefinedLogStream(aiDefaultLogStream_STDOUT,NULL);
	
				aiAttachLogStream(&stream);
	
				// ... same procedure, but this stream now writes the
				// log messages to assimp_log.txt
	
				stream = aiGetPredefinedLogStream(aiDefaultLogStream_FILE,"assimp_log.txt");
	
				aiAttachLogStream(&stream);
	
				// load the model
				// we are taking one of the postprocessing presets to avoid
				// spelling out 20+ single postprocessing flags here.

				std::string FileName=vml::strings::StringUtils::TrimAndLower(filename);

			//	vml::os::Message::Trace(L"%s\n", vml::strings::convert::ToWString(FileName).c_str());

				scene = aiImportFile(FileName.c_str(),aiProcessPreset_TargetRealtime_MaxQuality);

				if ( !scene ) vml::os::Error(L"Object %s , An error occured when reading file\n(%s)",
											 vml::strings::StringConverter::FromStringToWString(FileName).c_str(),
											 vml::strings::StringConverter::FromStringToWString(aiGetErrorString()).c_str());
				
				// gets scene bounding box
				
				get_bounding_box( scene,&scene_min,&scene_max);
	
				float tmp = scene_max.x-scene_min.x;
				tmp = scene_max.y - scene_min.y > tmp?scene_max.y - scene_min.y:tmp;
				tmp = scene_max.z - scene_min.z > tmp?scene_max.z - scene_min.z:tmp;
				scaleFactor = 1.f / tmp;

				// start importing
				
				std::string ImportedFile= vml::strings::SplitPath::GetTitle(FileName);
				std::string FullDirectory=vml::Paths.GetDir("meshes\\")+ImportedFile;
				std::string ImportedFileName = FullDirectory +"\\"+ImportedFile+".3df";

				vml::os::Warning("%s\n", FullDirectory.c_str());
				vml::os::Warning("%s\n", ImportedFileName.c_str());

				// windows specific 
				
				CreateDirectory(vml::strings::StringConverter::FromStringToWString(FullDirectory).c_str() ,NULL );
				
				// read textures
	
				std::vector< std::string > TextureFileNames;

	//			if ( !LoadGLTextures( scene ,FileName,TextureFileNames ) )
	//				vml::os::Error("Object %s , An error occured when reading textures",FileName.c_str());
		
				// read in meshes

				vml::meshes::MeshBuilder *Mesh= new vml::meshes::MeshBuilder(ImportedFileName);
				
				Mesh->Begin();
				
				int vertexcount=0;
				
				vml::os::Trace("------------------------------Meshes : %d-----------------------------------\n",scene->mNumMeshes);

				for (unsigned int n = 0; n < scene->mNumMeshes; ++n)
				{

					const struct aiMesh* mesh = scene->mMeshes[n];

					name = mesh->mName;
					vertices = mesh->mNumVertices;
					surfaces = mesh->mNumFaces;

					if (vertices == 0) vml::os::Error("Mesh ' %s ' without vertex information", FileName.c_str());
					if (surfaces == 0) vml::os::Error("Mesh ' %s ' without surface information", FileName.c_str());
					
					if ( vertices>0 && surfaces>=2)
					{
						std::string myname = name.C_Str();

						vml::os::Trace(L"Mesh : %s, vertices : %d, surfaces : %d, vertexcount : %d\n", vml::strings::StringConverter::FromStringToWString(myname).c_str(), vertices, surfaces, vertexcount);

						glm::vec3 Pos, Normal, Offset;
						glm::vec2 uv;

						scaleFactor = 1.0f;

						for (unsigned int i = 0; i < vertices; i++)
						{
							Pos = glm::vec3(mesh->mVertices[i].x, mesh->mVertices[i].y, mesh->mVertices[i].z);

							if (mesh->HasNormals())
								Normal = glm::vec3(mesh->mNormals[i].x, mesh->mNormals[i].y, mesh->mNormals[i].z);

							//	vml::os::Message::Trace("%d : P( %f, %f, %f ) , N( %f, %f, %f )\n",i,Pos.x,Pos.y,Pos.z,Normal.x,Normal.y,Normal.z );

							// store vertices

							if (mesh->HasTextureCoords(0))
							{
								uv = glm::vec2(mesh->mTextureCoords[0][i].x, 1.0f - mesh->mTextureCoords[0][i].y);

								//	vml::os::Message::Trace("%d : T( %f, %f )\n",i,Pos.x,Pos.y,Pos.z,Normal.x,Normal.y,Normal.z );

							}
							else
							{
								uv = glm::vec2(0, 0);

								//	vml::os::Message::Trace("%d : T( %f, %f )\n",i,Pos.x,Pos.y,Pos.z,Normal.x,Normal.y,Normal.z );

							}

							Mesh->AddVertex(Pos, Normal, uv, vml::colors::White);

							// computes offset for hierarchy building

							Offset += glm::vec3(Pos[0], Pos[1], Pos[2]);
						}

						// store surfaces

						for (unsigned int i = 0; i < surfaces; ++i)
						{
							const struct aiFace* face = &mesh->mFaces[i];

							int i1 = face->mIndices[0] + vertexcount;
							int i2 = face->mIndices[1] + vertexcount;
							int i3 = face->mIndices[2] + vertexcount;

					//		vml::os::Message::Trace("%d : i ( %d, %d, %d )\n", i, i1, i2, i3);

							Mesh->AddSurface(glm::ivec3(i1, i2, i3),0);
						}

						vertexcount += vertices;
					}
					else
					{
						std::string myname = name.C_Str();
						vml::os::Warning(L"Mesh : %s, vertices : %d, surfaces : %d, vertexcount : %d\n", vml::strings::StringConverter::FromStringToWString(myname).c_str(), vertices, surfaces, vertexcount);
					}
				}
				
				Mesh->Transform(glm::vec3(0, 0, 0), Rot, Scale);

				Mesh->End();
				
				Mesh->Save();

				Mesh->DumpMeshDataToFile("meshdata.txt");

				delete Mesh;
				
				// cleanup - calling 'aiReleaseImport' is important, as the library 
				// keeps internal resources until the scene is freed again. Not 
				// doing so can cause severe resource leaking.
	
				aiReleaseImport(scene);
		
				// We added a log stream to the library, it's our job to disable it
				// again. This will definitely release the last resources allocated
				// by Assimp.
	
				aiDetachAllLogStreams();
				
			}

			// -----------------------------------------------------------------------

			void ImportSubModels(const std::string &filename,
								const glm::vec3 &Rot = glm::vec3(0, 0, 0),
								const glm::vec3 &Scale = glm::vec3(1, 1, 1))
			{
				/*
				const struct aiScene* scene;
				unsigned int vertices;
				unsigned int surfaces;
				aiString name;
				aiVector3D min,max;
				struct aiLogStream stream;
				aiVector3D scene_min, scene_max;
				float scaleFactor;
				std::string FileText;

				// get a handle to the predefined STDOUT log stream and attach
				// it to the logging system. It remains active for all further
				// calls to aiImportFile(Ex) and aiApplyPostProcessing.
	
				stream = aiGetPredefinedLogStream(aiDefaultLogStream_STDOUT,NULL);
	
				aiAttachLogStream(&stream);
	
				// ... same procedure, but this stream now writes the
				// log messages to assimp_log.txt
	
				stream = aiGetPredefinedLogStream(aiDefaultLogStream_FILE,"assimp_log.txt");
	
				aiAttachLogStream(&stream);
	
				// load the model
				// we are taking one of the postprocessing presets to avoid
				// spelling out 20+ single postprocessing flags here.

				std::string FileName=vml::strings::manip::TrimAndLower(filename);

//				vml::os::Message::Trace(L"%s\n", vml::strings::convert::ToWString(FileName).c_str());

				scene = aiImportFile(FileName.c_str(),aiProcessPreset_TargetRealtime_MaxQuality);

				if ( !scene ) vml::os::Error(L"Object %s , An error occured when reading file\n(%s)",
													vml::strings::convert::ToWString(FileName).c_str(),
													vml::strings::convert::ToWString(aiGetErrorString()).c_str());
			
				// gets scene bounding box
				
				get_bounding_box( scene,&scene_min,&scene_max);
	
				float tmp = scene_max.x-scene_min.x;
				tmp = scene_max.y - scene_min.y > tmp?scene_max.y - scene_min.y:tmp;
				tmp = scene_max.z - scene_min.z > tmp?scene_max.z - scene_min.z:tmp;
				scaleFactor = 1.f / tmp;

				// start importing
				
				std::string ImportedFile = vml::strings::splitpath::GetTitle(FileName);
				std::string FullDirectory = vml::Paths.GetDir("meshes\\") + ImportedFile;
				std::string ImportedObjectFileName = ImportedFile + "\\" + ImportedFile + ".txt";

		//		vml::os::Message::Trace(L"%s\n", vml::strings::convert::ToWString(ImportedFileName).c_str());
		//		vml::os::Message::Trace(L"%s\n", vml::strings::convert::ToWString(ImportedObjectFileName).c_str());
		//		vml::os::Message::Trace(L"%s\n", vml::strings::convert::ToWString(FullDirectory).c_str());
				
				// windows specific 

				CreateDirectory(vml::strings::convert::ToWString(FullDirectory).c_str() ,NULL );
				
				// read textures
	
				std::vector< std::string > TextureFileNames;

	//			if ( !LoadGLTextures( scene ,FileName,TextureFileNames ) )
	//				vml::os::Error("Object %s , An error occured when reading textures",FileName.c_str());
		
				// read in meshes

				FileText  = "// Object File Format v1.4\n";
				FileText += "// All descriptors must be in camel case\n\n";
				FileText += "Object\n{\n";
				FileText += "\t// File name is :" + vml::strings::manip::TrimAndLower(ImportedObjectFileName) + "\n";
				FileText += "\t// Number of meshes in model : " +vml::strings::convert::IntToString(scene->mNumMeshes)+"\n\n";
				FileText += "\t" + vml::strings::manip::TrimAndLower(ImportedFile) + "\n\t{\n";

				for ( unsigned int n = 0; n < scene->mNumMeshes; ++n)
				{

					const struct aiMesh* mesh = scene->mMeshes[n];
		
					name=mesh->mName;
					vertices=mesh->mNumVertices;
					surfaces=mesh->mNumFaces;
					
					if (vertices==0) vml::os::Error(L"Mesh ' %s ' without vertex information" , vml::strings::convert::ToWString(FileName).c_str());
					if (surfaces==0) vml::os::Error(L"Mesh ' %s ' without surface information", vml::strings::convert::ToWString(FileName).c_str());
					if (!mesh->HasNormals()) vml::os::Error(L"Mesh ' %s ' without normals information", vml::strings::convert::ToWString(FileName).c_str());
							
					std::string myname = name.C_Str();

					FileText += "\t\t"+vml::strings::manip::TrimAndLower(myname)+"\n\t\t{\n";

					std::string ImportedMeshName = vml::strings::manip::TrimAndLower(ImportedFile + "\\" + myname + ".3df");

				//	vml::os::Message::Trace(L"Mesh : %s, vertices : %d, surfaces : %d\n",vml::strings::convert::ToWString(ImportedMeshName).c_str(),vertices,surfaces);

					FileText += "\t\t\t// Mesh has been imported by assimp\n";
					FileText += "\t\t\t//\n";
					FileText += "\t\t\t// Original name : " + vml::strings::manip::TrimAndLower(myname) + "\n";
					FileText += "\t\t\t// Vertices      : " + vml::strings::convert::IntToString(vertices)+"\n";
					FileText += "\t\t\t// Normals       : " + vml::strings::convert::IntToString(vertices) + "\n";
					if (mesh->HasTextureCoords(0))
						FileText += "\t\t\t// UV coords     : " + vml::strings::convert::IntToString(vertices) + "\n";
					else
						FileText += "\t\t\t// UV coords     : 0\n";
					FileText += "\t\t\t// Triangles     : " + vml::strings::convert::IntToString(surfaces) + "\n";
					FileText += "\n";
					FileText += "\t\t\tFileName=\"" + ImportedMeshName + "\";\n";
					FileText += "\t\t\tPos=0,0,0;\n";
					FileText += "\t\t\tScale=1,1,1;\n";
					FileText += "\t\t\tRot=0,0,0;\n";
					
					glm::vec3 Pos, Normal;
					glm::vec3 PositionOffset;
					glm::vec3 Origin;
					glm::vec2 uv;

					vml::meshes::CMesh3d *Mesh = new vml::meshes::CMesh3d();

					Mesh->Begin(vml::Paths.GetDir("meshes\\") + ImportedMeshName);
									
					glm::vec3 BoundingBoxMin = glm::vec3( FLT_MAX,  FLT_MAX,  FLT_MAX);
					glm::vec3 BoundingBoxMax = glm::vec3(-FLT_MAX, -FLT_MAX, -FLT_MAX);

					for ( unsigned int i=0; i<vertices; i++ )
					{
						
						Pos=glm::vec3(mesh->mVertices[i].x,mesh->mVertices[i].y,mesh->mVertices[i].z);

						Normal = glm::vec3(mesh->mNormals[i].x, mesh->mNormals[i].y, mesh->mNormals[i].z);

						// store texture coords 

						if ( mesh->HasTextureCoords(0) )
						{
							uv=glm::vec2 ( mesh->mTextureCoords[0][i].x,1.0f-mesh->mTextureCoords[0][i].y );

							//	vml::os::Message::Trace("%d : T( %f, %f )\n",i,Pos.x,Pos.y,Pos.z,Normal.x,Normal.y,Normal.z );

						}
						else
						{
							uv=glm::vec2(0,0);

							//	vml::os::Message::Trace("%d : T( %f, %f )\n",i,Pos.x,Pos.y,Pos.z,Normal.x,Normal.y,Normal.z );

						}

						Mesh->AddVertex( Pos,Normal,uv,vml::colors::White );

						if (Pos[0] <= BoundingBoxMin.x) BoundingBoxMin.x = Pos[0];
						if (Pos[1] <= BoundingBoxMin.y) BoundingBoxMin.y = Pos[1];
						if (Pos[2] <= BoundingBoxMin.z) BoundingBoxMin.z = Pos[2];
						
						if (Pos[0] >= BoundingBoxMax.x) BoundingBoxMax.x = Pos[0];
						if (Pos[1] >= BoundingBoxMax.y) BoundingBoxMax.y = Pos[1];
						if (Pos[2] >= BoundingBoxMax.z) BoundingBoxMax.z = Pos[2];
						
						PositionOffset += Pos;

					}		 

					if (n==0) Origin = PositionOffset;

					PositionOffset = (BoundingBoxMax + BoundingBoxMin)*0.5f;

					FileText += "\t\t\tPosOffset=" +
						vml::strings::convert::DoubleToString(PositionOffset.x) + "," +
						vml::strings::convert::DoubleToString(PositionOffset.y) + "," +
						vml::strings::convert::DoubleToString(PositionOffset.z) + ";\n";

//					vml::os::Message::Trace(L"%f, %f %f\n",PositionOffset.x,PositionOffset.y,PositionOffset.z );

					// store surfaces

					for ( unsigned int i = 0; i < surfaces; ++i)
					{
						
						const struct aiFace* face = &mesh->mFaces[i];
		
			//			vml::os::Message::Trace("%d : i ( %d, %d, %d )\n",i,face->mIndices[0],face->mIndices[1],face->mIndices[2] );
		
						Mesh->AddSurface( glm::ivec3(face->mIndices[0],face->mIndices[1],face->mIndices[2]) );
					
					}

					// mesh has custom normals

					Mesh->End(vml::meshes::CMesh3d::COMPUTE_SHARED_NORMALS |
							  vml::meshes::CMesh3d::COMPUTE_TRANSFORMATIONS,
							  glm::vec3(0, 0, 0), Rot, Scale);

					Mesh->Save();

					delete Mesh;

					FileText += "\t\t}\n";

				}

				FileText += "\t}\n";
				FileText += "}\n";

				vml::strings::manip::SaveText(vml::Paths.GetDir("meshes\\") + ImportedObjectFileName, FileText);

				// cleanup - calling 'aiReleaseImport' is important, as the library 
				// keeps internal resources until the scene is freed again. Not 
				// doing so can cause severe resource leaking.
	
				aiReleaseImport(scene);
		
				// We added a log stream to the library, it's our job to disable it
				// again. This will definitely release the last resources allocated
				// by Assimp.
	
				aiDetachAllLogStreams();
				*/
			}

			// -----------------------------------------------------------------------
			// ctor / dtor

			CModelImporter3d()
			{}

			~CModelImporter3d()
			{}

};

/*

void color4_to_float4(const aiColor4D *c, float f[4])
{
	f[0] = c->r;
	f[1] = c->g;
	f[2] = c->b;
	f[3] = c->a;
}

void set_float4(float f[4], float a, float b, float c, float d)
{
	f[0] = a;
	f[1] = b;
	f[2] = c;
	f[3] = d;
}

void apply_material(const struct aiMaterial *mtl)
{
	float c[4];

	GLenum fill_mode;
	int ret1, ret2;
	aiColor4D diffuse;
	aiColor4D specular;
	aiColor4D ambient;
	aiColor4D emission;
	float shininess, strength;
	int two_sided;
	int wireframe;
	unsigned int max;

	set_float4(c, 0.8f, 0.8f, 0.8f, 1.0f);
	if(AI_SUCCESS == aiGetMaterialColor(mtl, AI_MATKEY_COLOR_DIFFUSE, &diffuse))
		color4_to_float4(&diffuse, c);
	glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, c);

	set_float4(c, 0.0f, 0.0f, 0.0f, 1.0f);
	if(AI_SUCCESS == aiGetMaterialColor(mtl, AI_MATKEY_COLOR_SPECULAR, &specular))
		color4_to_float4(&specular, c);
	glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, c);

	set_float4(c, 0.2f, 0.2f, 0.2f, 1.0f);
	if(AI_SUCCESS == aiGetMaterialColor(mtl, AI_MATKEY_COLOR_AMBIENT, &ambient))
		color4_to_float4(&ambient, c);
	glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, c);

	set_float4(c, 0.0f, 0.0f, 0.0f, 1.0f);
	if(AI_SUCCESS == aiGetMaterialColor(mtl, AI_MATKEY_COLOR_EMISSIVE, &emission))
		color4_to_float4(&emission, c);
	glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, c);

	max = 1;
	ret1 = aiGetMaterialFloatArray(mtl, AI_MATKEY_SHININESS, &shininess, &max);
	if(ret1 == AI_SUCCESS) {
    	max = 1;
    	ret2 = aiGetMaterialFloatArray(mtl, AI_MATKEY_SHININESS_STRENGTH, &strength, &max);
		if(ret2 == AI_SUCCESS)
			glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, shininess * strength);
        else
        	glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, shininess);
    }
	else {
		glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 0.0f);
		set_float4(c, 0.0f, 0.0f, 0.0f, 0.0f);
		glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, c);
	}

	max = 1;
	if(AI_SUCCESS == aiGetMaterialIntegerArray(mtl, AI_MATKEY_ENABLE_WIREFRAME, &wireframe, &max))
		fill_mode = wireframe ? GL_LINE : GL_FILL;
	else
		fill_mode = GL_FILL;
	glPolygonMode(GL_FRONT_AND_BACK, fill_mode);

	max = 1;
	if((AI_SUCCESS == aiGetMaterialIntegerArray(mtl, AI_MATKEY_TWOSIDED, &two_sided, &max)) && two_sided)
		glDisable(GL_CULL_FACE);
	else 
		glEnable(GL_CULL_FACE);
}
*/