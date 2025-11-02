uniform sampler2D texture;
uniform float time;
uniform bool glitch;

void main() {
    vec2 uv = gl_TexCoord[0].xy;
    
    // CRT curvature
    vec2 center = uv - 0.5;
    float dist = length(center);
    float curvature = 0.1;
    uv = uv + center * dist * dist * curvature;
    
    // Screen edge darkening (vignette)
    float vignette = smoothstep(0.7, 0.4, dist);
    
    // Scanlines
    float scanline = sin(uv.y * 800.0) * 0.04;
    
    // Horizontal scanline movement
    scanline += sin(uv.y * 400.0 + time * 2.0) * 0.02;
    
    // RGB shift (chromatic aberration)
    vec2 offset = vec2(0.002, 0.0);
    float r = texture2D(texture, uv + offset).r;
    float g = texture2D(texture, uv).g;
    float b = texture2D(texture, uv - offset).b;
    
    vec3 color = vec3(r, g, b);
    
    // Apply scanlines
    color -= scanline;
    
    // Apply vignette
    color *= vignette;
    
    // Glitch effect
    if (glitch) {
        float glitchAmount = sin(time * 50.0) * 0.1;
        uv.x += glitchAmount * step(0.5, sin(uv.y * 10.0 + time * 20.0));
        color = texture2D(texture, uv).rgb;
        color += vec3(sin(time * 100.0), 0.0, cos(time * 100.0)) * 0.3;
    }
    
    // Screen flicker
    float flicker = 0.95 + sin(time * 60.0) * 0.05;
    color *= flicker;
    
    // Phosphor glow persistence
    color += color * 0.1;
    
    // Final color with slight green tint (like old monitors)
    color *= vec3(0.9, 1.0, 0.9);
    
    gl_FragColor = vec4(color, 1.0);
}
