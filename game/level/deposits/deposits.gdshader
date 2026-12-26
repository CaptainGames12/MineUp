shader_type canvas_item;
render_mode blend_mix, unshaded;
uniform sampler2D SCREEN_TEXTURE: hint_screen_texture;
uniform float intensity = 5.0;
void fragment() {
	vec3 rgb = texture(TEXTURE, UV).rgb;
	vec3 new_color = vec3(
		float(int(rgb.x*10.0)),
		float(int(rgb.y*10.0)),
		float(int(rgb.z*10.0))
	);
	//vec3 new_color = rgb;
	float alpha = 0.0;
	vec3 light_color = rgb;
	if(!((new_color.x == new_color.y) && (new_color.y == new_color.z))){
		light_color = rgb * COLOR.rgb * intensity;
		COLOR = vec4(light_color, COLOR.a);
	}
	else{
		light_color = rgb;
		COLOR = vec4(light_color, alpha);
	}

}
