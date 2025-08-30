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
    
	float shadow = texture(shadowMap, projCoords); 


/*
    // perform perspective divide

    vec3 projCoords = fragPosLightSpace.xyz / fragPosLightSpace.w;
    
	// transform to [0,1] range
    
	projCoords = projCoords * 0.5 + 0.5;
	
	// get closest depth value from light's perspective (using [0,1] range fragPosLight as coords)
    
	float closestDepth = texture(shadowMap, projCoords.xy).r; 
    
	// get depth of current fragment from light's perspective
    
	float currentDepth = projCoords.z;
    
	// check whether current frag pos is in shadow
	
	float bias = max(0.005 * (1.0 - dot(normal, lightPos)), 0.0005);  

	float shadow=1.0;
	if ( closestDepth>currentDepth-bias) shadow=0.0f;
	
//	float shadow = currentDepth - bias > closestDepth  ? 1.0 : 0.0;  
 //   if ( currentDepth>1.0)
//		shadow=0.0;
	*/
	/*
	// pcf 

	float shadow = 0.0;
	float pcfDepth;
	vec2 texelSize = 1.0 / textureSize(shadowMap, 0);

	pcfDepth = texture(shadowMap, projCoords.xy + vec2(-1, -1) * texelSize).r; 
	shadow += currentDepth - bias > pcfDepth ? 1.0 : 0.0;        
	pcfDepth = texture(shadowMap, projCoords.xy + vec2(-1,  0) * texelSize).r; 
	shadow += currentDepth - bias > pcfDepth ? 1.0 : 0.0;        
	pcfDepth = texture(shadowMap, projCoords.xy + vec2(-1,  1) * texelSize).r; 
	shadow += currentDepth - bias > pcfDepth ? 1.0 : 0.0;        

	pcfDepth = texture(shadowMap, projCoords.xy + vec2(0, -1) * texelSize).r; 
	shadow += currentDepth - bias > pcfDepth ? 1.0 : 0.0;        
	pcfDepth = texture(shadowMap, projCoords.xy + vec2(0,  0) * texelSize).r; 
	shadow += currentDepth - bias > pcfDepth ? 1.0 : 0.0;        
	pcfDepth = texture(shadowMap, projCoords.xy + vec2(0,  1) * texelSize).r; 
	shadow += currentDepth - bias > pcfDepth ? 1.0 : 0.0;        

	pcfDepth = texture(shadowMap, projCoords.xy + vec2(1, -1) * texelSize).r; 
	shadow += currentDepth - bias > pcfDepth ? 1.0 : 0.0;        
	pcfDepth = texture(shadowMap, projCoords.xy + vec2(1,  0) * texelSize).r; 
	shadow += currentDepth - bias > pcfDepth ? 1.0 : 0.0;        
	pcfDepth = texture(shadowMap, projCoords.xy + vec2(1,  1) * texelSize).r; 
	shadow += currentDepth - bias > pcfDepth ? 1.0 : 0.0;        

	shadow /= 9.0;
	*/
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
   
    vec3 lighting = (ambient + (1.0 - shadow) * (diffuse + specular)) * color;    
    
    FragColor = vec4(lighting, 1.0);
}