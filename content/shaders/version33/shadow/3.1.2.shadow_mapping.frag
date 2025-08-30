#version 330 core

out vec4 FragColor;

in VS_OUT 
{
    vec3 FragPos;
    vec3 Normal;
    vec2 TexCoords;
    vec4 FragPosLightSpace;
} fs_in;

uniform sampler2D diffuseTexture;
uniform sampler2DShadow shadowMap;
uniform vec3 lightPos;
uniform vec3 viewPos;

float ShadowCalculation(vec4 fragPosLightSpace,vec3 normal)
{

   // perform perspective divide

    vec3 projCoords = fragPosLightSpace.xyz / fragPosLightSpace.w;
    
	// transform to [0,1] range
    
	projCoords = projCoords * 0.5 + 0.5;
	
	// get closest depth value from light's perspective (using [0,1] range fragPosLight as coords)

	float bias = max(0.005 * (1.0 - dot(normal, lightPos)), 0.0005);  
    
	float shadow = 1.0-texture(shadowMap, projCoords-vec3(0,0,bias)); 

	return shadow;
}

void main()
{           

	/*
		vec3 color = texture(diffuseTexture, fs_in.TexCoords).rgb;
    
	    // set the specular term to black

		vec4 spec = vec4(0.0);

		// normalize both input vectors

		float intensity = max(dot(Normal,Ldir), 0.0);
 
		// if the vertex is lit compute the specular color
    
		if (intensity > 0.0) 
		{
			// compute the half vector

			vec3 h = normalize(Ldir + Eye);  
    
			// compute the specular term into spec
    
			float intSpec = max(dot(h,Normal), 0.0);
    
			spec = Specular * pow(intSpec,Shininess);
		}

		FragColor = max(intensity *  Diffuse + spec, Ambient);

	*/
    
	vec3 color = texture(diffuseTexture, fs_in.TexCoords).rgb;
    vec3 normal = fs_in.Normal;
    vec3 lightColor = vec3(1.0);

    // ambient
    
	vec3 ambient = 0.15 * color;
    
	// diffuse
    
	vec3 lightDir =normalize(lightPos - fs_in.FragPos);
    float diff = max(dot(lightDir, normal), 0.0);
    vec3 diffuse = diff * lightColor;
    
	// specular
  
    vec3 viewDir =normalize(viewPos - fs_in.FragPos);
    vec3 halfwayDir = normalize(lightDir + viewDir);  
    float spec = pow(max(dot(normal, halfwayDir), 0.0), 500.0);
    vec3 specular = spec * lightColor;    
  
	// calculate shadow
    
	float shadow = ShadowCalculation(fs_in.FragPosLightSpace,normal);                      
   
    vec3 lighting = (ambient + shadow * (diffuse + specular)) * color;    
    
    FragColor = vec4(lighting, 1.0);
}


/*
attribute vec3 inputPosition;
attribute vec2 inputTexCoord;
attribute vec3 inputNormal;

uniform mat4 projection, modelview, normalMat;
uniform int mode;

varying vec4 forFragColor;

const vec3 lightPos = vec3(1.0, 1.0, 1.0);
const vec3 diffuseColor = vec3(0.5, 0.0, 0.0);
const vec3 specColor = vec3(1.0, 1.0, 1.0);

void main()
{
  gl_Position = projection * modelview * vec4(inputPosition, 1.0);

  // all following gemetric computations are performed in the
  // camera coordinate system (aka eye coordinates)
  
  vec3 normal = vec3(normalMat * vec4(inputNormal, 0.0));
  vec4 vertPos4 = modelview * vec4(inputPosition, 1.0);
  vec3 vertPos = vec3(vertPos4) / vertPos4.w;
  vec3 lightDir = normalize(lightPos - vertPos);
  vec3 reflectDir = reflect(-lightDir, normal);
  vec3 viewDir = normalize(-vertPos);

  float lambertian = max(dot(lightDir,normal), 0.0);
  float specular = 0.0;
  
  if(lambertian > 0.0) 
  {
    float specAngle = max(dot(reflectDir, viewDir), 0.0);
    specular = pow(specAngle, 4.0);

    // the exponent controls the shininess (try mode 2)
    if(mode == 2)  specular = pow(specAngle, 16.0);
       
    // according to the rendering equation we would need to multiply
    // with the the "lambertian", but this has little visual effect
    if(mode == 3) specular *= lambertian;
    // switch to mode 4 to turn off the specular component
    if(mode == 4) specular *= 0.0;
  }
  
  forFragColor = vec4(lambertian*diffuseColor + specular*specColor, 1.0);
}
          
*/
