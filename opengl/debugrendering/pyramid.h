#pragma once

namespace vml
{
	namespace debugrendering
	{

		/////////////////////////////////////////////////////////////////
		// mesh class

		class Pyramid
		{
			unsigned int	Vertices;			// Vertices for this mesh
			unsigned int	Indices;			// vbo indices for surfaces
			float			Radius;				// radius
			glm::vec3		BoundingBoxMin;		// bounding box minimum
			glm::vec3		BoundingBoxMax;		// bounding box maximum
			glm::vec3		BoundingBoxExtents; // bounding box dimensions
			GLuint			VAOid;				// vertex array object id
			GLuint			VertexBufferObject; // vertex buffer object
			GLuint			IndexBufferObject;	// surface index buffer object

			// vertices

			inline static const Vertex3d vdata[] =
			{
				{  0.5f, -0.5f, -0.5f, 1,  0		, 0.447214f, -0.894427f , 1   , 0 ,   1,1,1,1 , 0,0,0,0,0,0,0,0,0,0,0,0 },
				{ -0.5f, -0.5f, -0.5f, 1,  0		, 0.447214f, -0.894427f,  0   , 0,    1,1,1,1 , 0,0,0,0,0,0,0,0,0,0,0,0 },
				{  0.0f,  0.5f,  0.0f, 1,  0		, 0.447214f, -0.894427f,  0.5f, 0.5f, 1,1,1,1 , 0,0,0,0,0,0,0,0,0,0,0,0 },
				{  0.5f, -0.5f,  0.5f, 1,  0.894427f, 0.447214f,  0        ,  1   , 1,    1,1,1,1 , 0,0,0,0,0,0,0,0,0,0,0,0 },
				{  0.5f, -0.5f, -0.5f, 1,  0.894427f, 0.447214f,  0        ,  1   , 0,    1,1,1,1 , 0,0,0,0,0,0,0,0,0,0,0,0 },
				{  0.0f,  0.5f,  0.0f, 1,  0.894427f, 0.447214f,  0        ,  0.5f, 0.5f, 1,1,1,1 , 0,0,0,0,0,0,0,0,0,0,0,0 },
				{ -0.5f, -0.5f,  0.5f, 1,  0		, 0.447214f,  0.894427f,  0   , 1,    1,1,1,1 , 0,0,0,0,0,0,0,0,0,0,0,0 },
				{  0.5f, -0.5f,  0.5f, 1,  0		, 0.447214f,  0.894427f,  1   , 1,    1,1,1,1 , 0,0,0,0,0,0,0,0,0,0,0,0 },
				{  0.0f,  0.5f,  0.0f, 1,  0		, 0.447214f,  0.894427f,  0.5f, 0.5f, 1,1,1,1 , 0,0,0,0,0,0,0,0,0,0,0,0 },
				{ -0.5f, -0.5f, -0.5f, 1, -0.894427f, 0.447214f,  0        ,  0   , 0,    1,1,1,1 , 0,0,0,0,0,0,0,0,0,0,0,0 },
				{ -0.5f, -0.5f,  0.5f, 1, -0.894427f, 0.447214f,  0        ,  0   , 1,    1,1,1,1 , 0,0,0,0,0,0,0,0,0,0,0,0 },
				{  0.0f,  0.5f,  0.0f, 1, -0.894427f, 0.447214f,  0        ,  0.5f, 0.5f, 1,1,1,1 , 0,0,0,0,0,0,0,0,0,0,0,0 }

			};

			// surfaces

			inline static const GLuint idata[] =
			{
				  0,  1,  2,
				  3,  4,  5,
				  6,  7,  8,
				  9, 10, 11,
				  0,  3,  1,
				  1,  3,  6
			};

		private:

			// ---------------------------------------------------------------
			// load mesh , path is embedded into filename ,no args needed

			bool Load()
			{

				Vertices = sizeof(vdata) / sizeof(Vertex3d);
				Indices = sizeof(idata) / sizeof(GLuint);

				// Create the vertex array object for the mesh.
				//
				// The buffer objects that are to be used by the vertex stage of the GL
				// are collected together to form a vertex array object. All state related
				// to the definition of data used by the vertex processor is encapsulated
				// in a vertex array object.
				//
				// Vertex array objects maintain state. Any required vertex and index
				// buffer objects are created and bound to the vertex array object. Then
				// any vertex shader generic shader input variables are mapped to the
				// vertex data stored in the vertex buffer objects bound to the vertex
				// array object. All of this only needs to be done once when using vertex
				// array objects.

				// Clear VAO

				if (VAOid) { glDeleteVertexArrays(1, &VAOid); VAOid = 0; }
				if (IndexBufferObject) { glDeleteBuffers(1, &IndexBufferObject); IndexBufferObject = 0; }
				if (VertexBufferObject) { glDeleteBuffers(1, &VertexBufferObject); VertexBufferObject = 0; }

				// Create the VAO

				// Map the generic vertex attributes used by the mesh's shader program to
				// the mesh's vertex data stored in the vertex buffer object.

				GLuint AttributePosition = vml::shaders::GlShaderProgram::ATTRIBUTE_POSITION;
				GLuint AttributeNormal = vml::shaders::GlShaderProgram::ATTRIBUTE_NORMAL;
				GLuint AttributeTexCoord = vml::shaders::GlShaderProgram::ATTRIBUTE_TEXCOORD;
				GLuint AttributeColor = vml::shaders::GlShaderProgram::ATTRIBUTE_COLOR;

				glGenVertexArrays(1, &VAOid);
				glBindVertexArray(VAOid);

				// Create the Vertex Buffer Object 

				glGenBuffers(1, &VertexBufferObject);
				glBindBuffer(GL_ARRAY_BUFFER, VertexBufferObject);
				glBufferData(GL_ARRAY_BUFFER, Vertices * sizeof(Vertex3d), &vdata[0], GL_STATIC_DRAW);

				// Create the Index Buffer Object 

				glGenBuffers(1, &IndexBufferObject);
				glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, IndexBufferObject);
				glBufferData(GL_ELEMENT_ARRAY_BUFFER, Indices * sizeof(unsigned int), &idata[0], GL_STATIC_DRAW);

				// specify vertex attributes

				glEnableVertexAttribArray(AttributePosition);
				glEnableVertexAttribArray(AttributeNormal);
				glEnableVertexAttribArray(AttributeTexCoord);
				glEnableVertexAttribArray(AttributeColor);

				glVertexAttribPointer(AttributePosition, 4, GL_FLOAT, GL_FALSE, sizeof(Vertex3d), (GLubyte*)0 + 0 * sizeof(GLfloat));
				glVertexAttribPointer(AttributeNormal, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex3d), (GLubyte*)0 + 4 * sizeof(GLfloat));
				glVertexAttribPointer(AttributeTexCoord, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex3d), (GLubyte*)0 + 7 * sizeof(GLfloat));
				glVertexAttribPointer(AttributeColor, 4, GL_FLOAT, GL_FALSE, sizeof(Vertex3d), (GLubyte*)0 + 9 * sizeof(GLfloat));

				// unbinds buffers

				glBindVertexArray(0);
				glBindBuffer(GL_ARRAY_BUFFER, 0);
				glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

				return false;
			}

		public:

			// ---------------------------------------------------------------
			//	query functions 

			unsigned int	  GetVertexCount()		   const { return Vertices; }				// get mesh Vertex array size
			float			  GetRadius()			   const { return Radius; }					// get mesh bounding sphere radius
			unsigned int	  GetIndicesCount()		   const { return Indices; }				// get mesh indices array
			GLuint			  GetVAOId()			   const { return VAOid; }					// get mesh vao id
			GLuint			  GetVBOId()			   const { return VertexBufferObject; }		// get vbo id
			GLuint			  GetIBOId()			   const { return IndexBufferObject; }		// get ibo id
			const glm::vec3   &GetBoundingBoxMin()	   const { return BoundingBoxMin; }			// get mesh minimum bounding box
			const glm::vec3   &GetBoundingBoxMax()	   const { return BoundingBoxMax; }			// get mesh maximum bounding box
			const glm::vec3   &GetBoundingBoxExtents() const { return BoundingBoxExtents; }		// get mesh bounding box extents

			/////////////////////////////////////////////////////////////////////////////////////////
			// draw bounding sphere for model's object

			void DrawWire(const glm::vec3 &pos,
						const float radius,
						const glm::vec4 &col,
						vml::views::View *view)
			{
				if (view == nullptr)
					vml::os::Error("DebugRender : Null view matrix for sphere rendering");

				glm::mat4 m;

				float *mptr = glm::value_ptr(m);

				// scale parent matrix

				mptr[0] = radius;
				mptr[1] = 0;
				mptr[2] = 0;
				mptr[3] = 0;
				mptr[4] = 0;
				mptr[5] = radius;
				mptr[6] = 0;
				mptr[7] = 0;
				mptr[8] = 0;
				mptr[9] = 0;
				mptr[10] = radius;
				mptr[11] = 0;
				mptr[12] = pos.x;
				mptr[13] = pos.y;
				mptr[14] = pos.z;
				mptr[15] = 1;

				glm::mat4 mvp = view->GetViewProjection() * m;

				// Use debug shader

				vml::shaders::GlShaderProgram *shader = vml::ShaderStore->SingleColorShader;

				GLuint shaderProgram = shader->GetID();

				glUseProgram(shaderProgram);

				glUniformMatrix4fv(shader->GetModelViewProjectionMatrixLocation(), 1, GL_FALSE, glm::value_ptr(mvp));

				glUniform4f(shader->GetColorLocation(), col[0], col[1], col[2], col[3]);

				glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
				glEnable(GL_CULL_FACE);
				glBindVertexArray(GetVAOId());
				glDrawElements(
								GL_TRIANGLES,					// mode
								GetIndicesCount(),		// count
								GL_UNSIGNED_INT,				// type
					(void*)0						// element array buffer offset
				);
				// unbind everything

				glBindVertexArray(0);
				glBindBuffer(GL_ARRAY_BUFFER, 0);
				glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
				glUseProgram(0);

			}

			// ---------------------------------------------------------------
			// constructors / destructors

			Pyramid()
			{
				Vertices = 0;
				Indices = 0;
				Radius = 0.5f;										// nel futuro il raggio deve essere 1
				BoundingBoxMin = glm::vec3(-0.5, -0.5, -0.5);
				BoundingBoxMax = glm::vec3(0.5, 0.5, 0.5);
				BoundingBoxExtents = glm::vec3(1, 1, 1);
				VAOid = 0;
				VertexBufferObject = 0;
				IndexBufferObject = 0;
				Load();
			}

			// destructor

			~Pyramid()
			{
				if (VAOid) { glDeleteVertexArrays(1, &VAOid); VAOid = 0; }
				if (IndexBufferObject) { glDeleteBuffers(1, &IndexBufferObject); IndexBufferObject = 0; }
				if (VertexBufferObject) { glDeleteBuffers(1, &VertexBufferObject); VertexBufferObject = 0; }
			}

		};

	} // end of meshes namespace

} // end of vml namespace
