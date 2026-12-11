#include "Scene4.h"
#include "Particle.h"
#include "GeneradorFuerzas.h"

void Scene4::init() {

}

void Scene4::update(double dt) {
	for (auto& obj : v_objects) {
		obj->update(dt);
	}
}

void Scene4::keyPress(unsigned char key, const physx::PxTransform& cameraTransform) {
	switch (std::toupper(key)) {
	case 'P': generateSpringDemo(); break;
	case 'B': generateBuoyancyDemo(); break;
	default: break;
	}
}

void Scene4::generateSpringDemo() {
	Particle* p1 = new Particle(ParticleDesc().position({-10, 10, 0}).velocity({0, 0, 0}).acceleration({0, 0, 0}).damping(0.85f).lifeTime(60.0f));
	Particle* p2 = new Particle(ParticleDesc().position({10, 10, 0}).velocity({0, 0, 0}).acceleration({0, 0, 0}).damping(0.85f).lifeTime(60.0f).mass(2.0f));
	
	SpringForce* spring1 = new SpringForce(1, 10, p2);
	p1->addForce(spring1);
	SpringForce* spring2 = new SpringForce(1, 10, p1);
	p2->addForce(spring2);

	v_objects.push_back(p1);
	v_objects.push_back(p2);

	Particle* p3 = new Particle(ParticleDesc().position({ -10, 20, 0 }).velocity({ 0, 0, 0 }).acceleration({ 0, 0, 0 }).damping(0.85f).lifeTime(60.0f));
	AnchoredSpringForce* anchoredSpring = new AnchoredSpringForce(1, 10, { 10.0f, 20.0f, 0.0f });
	anchoredSpring->setLive(60.0f);
	p3->addForce(anchoredSpring);
	v_objects.push_back(p3);
}

void Scene4::generateBuoyancyDemo() {
	Particle* p1 = new Particle(ParticleDesc().position({ 10, 10, 0 }).velocity({ 0, 0, 0 }).acceleration(GRAVITY).damping(0.85f).lifeTime(60.0f).mass(1.0f).shape(physx::PxBoxGeometry(1.0f, 1.0f, 1.0f)));
	Particle* p2 = new Particle(ParticleDesc().position({ 10, 0, 0 }).velocity({ 0, 0, 0 }).acceleration({ 0, 0, 0 }).damping(0.85f).lifeTime(60.0f).mass(1000.0f).shape(physx::PxBoxGeometry(1000.0f, 1.0f, 1000.0f)).color({ 0, 0, 1, 0.65 }));
	BuoyancyForce* buoyancy1 = new BuoyancyForce(2.0f, 8.0f, 1.0f);
	buoyancy1->setLiquid(p2);
	p1->addForce(buoyancy1);
	v_objects.push_back(p1);
	v_objects.push_back(p2);
}