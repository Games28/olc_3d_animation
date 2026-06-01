#include "engine_3d.h"
using cmn::vf3d;
using cmn::Mat4;

constexpr float Pi=3.1415927f;

#include "mesh.h"

#include "aabb.h"
#include "utils.h"
namespace cmn {
	using AABB2=AABB_generic<olc::vf2d>;

	olc::vf2d polar(float rad, float angle) {
		return polar_generic<olc::vf2d>(rad, angle);
	}
}



#include <unordered_map>


#include "animated_mesh.h"

float fract(float x) {
	return x-std::floor(x);
}

struct Example : cmn::Engine3D {
	Example() {
		sAppName="A* Navigation";
	}

	//camera positioning
	float cam_yaw=Pi/2;
	float cam_pitch=0;

	vf3d weapon_pos;

	//ui stuff
	vf3d mouse_dir;
	bool show_graph=true;

	//scene stuff
	Mesh terrain;
	std::list<Mesh> obstacles;

	
	//route fanciness
	std::vector<olc::Sprite*> texture_atlas;
	float anim_timer=0;


	const float time_per_seg=1.3f;
	float seg_timer=0;
	int seg_ix=0;

	//super fancy stuff!
	AnimatedMesh knight;

	
	
	float pi_angle = Pi / 180.0f;
	float counter = 0;

	bool user_create() override {
		cam_pos = { -2.655, 1.409, -1.1515 };
		light_pos = { 0, 45, 0 };

		try{
			knight = AnimatedMesh::load("assets/models/knight", 1, 20);


		}
		catch (const std::exception& e) {
			std::cout << "  " << e.what() << '\n';
			return false;
		}

		return true;
	}

	bool user_destroy() override {
		
		
		return true;
	}

	bool user_update(float dt) override {
		//look up, down
		if(GetKey(olc::Key::UP).bHeld) cam_pitch+=dt;
		if(cam_pitch>Pi/2) cam_pitch=Pi/2-.001f;
		if(GetKey(olc::Key::DOWN).bHeld) cam_pitch-=dt;
		if(cam_pitch<-Pi/2) cam_pitch=.001f-Pi/2;

		//look left, right
		if(GetKey(olc::Key::LEFT).bHeld) cam_yaw-=dt;
		if(GetKey(olc::Key::RIGHT).bHeld) cam_yaw+=dt;

		//polar to cartesian
		cam_dir=vf3d(
			std::cos(cam_yaw)*std::cos(cam_pitch),
			std::sin(cam_pitch),
			std::sin(cam_yaw)*std::cos(cam_pitch)
		);
		float speed = dt;
		//move up, down
		if (GetKey(olc::Key::SPACE).bHeld) cam_pos.y += 4.f * speed;
		if (GetKey(olc::Key::SHIFT).bHeld) cam_pos.y -= 4.f * speed;

		//move forward, backward
		vf3d fb_dir(std::cos(cam_yaw), 0, std::sin(cam_yaw));
		if (GetKey(olc::Key::W).bHeld) cam_pos += 5.f * speed * fb_dir;
		if (GetKey(olc::Key::S).bHeld) cam_pos -= 3.f * speed * fb_dir;

		//move left, right
		vf3d lr_dir(fb_dir.z, 0, -fb_dir.x);
		if (GetKey(olc::Key::A).bHeld) cam_pos += 4.f * speed * lr_dir;
		if (GetKey(olc::Key::D).bHeld) cam_pos -= 4.f * speed * lr_dir;

		anim_timer += dt;

		seg_timer += dt;

		if (seg_timer > time_per_seg) {
			seg_timer = 0;

			seg_ix++;
			
		}

		
		
		return true;
	}

	


	

	bool user_geometry() override {
		

		knight.translation = { 0,0,0 };
		//rotate based on segment xz plane projection
		float t = seg_timer / time_per_seg;
		knight.rotation.y = Pi / 2;
		knight.updateTransforms();
		knight.applyAnimation(t);
		//add animated geometry
		tris_to_project.insert(tris_to_project.end(), knight.tris.begin(), knight.tris.end());
		return true;
	}

	bool user_render() override {
		Clear(olc::Pixel(60, 60, 60));

		resetBuffers();

		for (const auto& t : tris_to_draw) {
			if (t.id == -1) {
				FillDepthTriangle(
					t.p[0].x, t.p[0].y, t.t[0].w,
					t.p[1].x, t.p[1].y, t.t[1].w,
					t.p[2].x, t.p[2].y, t.t[2].w,
					t.col, t.id
				);
			}
			else {
				SetPixelMode(olc::Pixel::Mode::ALPHA);
				FillTexturedDepthTriangle(
					t.p[0].x, t.p[0].y, t.t[0].u, t.t[0].v, t.t[0].w,
					t.p[1].x, t.p[1].y, t.t[1].u, t.t[1].v, t.t[1].w,
					t.p[2].x, t.p[2].y, t.t[2].u, t.t[2].v, t.t[2].w,
					texture_atlas[t.id], olc::WHITE, t.id
				);
				SetPixelMode(olc::Pixel::Mode::NORMAL);
			}
		}

		DrawString(20, 20, "pos.x " + std::to_string(cam_pos.x) + "pos.y " + std::to_string(cam_pos.y) +
			"pos.z " + std::to_string(cam_pos.z));

		return true;
	}
};

int main() {
	Example e;
	if(e.Construct(800, 600, 1, 1, false, true)) e.Start();

	return 0;
}