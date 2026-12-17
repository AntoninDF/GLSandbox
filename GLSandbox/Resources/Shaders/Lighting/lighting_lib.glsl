vec3 phong(vec3 L, vec3 I, vec3 N, vec3 diffuseColor, vec3 specularColor, float specularIntensity)
{
	float diffuse = clamp(dot(L, N), 0, 1);
	vec3 R = 2*N - L;
	float specular = clamp(pow(dot(R, I), specularIntensity), 0, 1);
	return diffuseColor * diffuse + specularColor * specular;
}