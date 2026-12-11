#pragma once
#include "Scene.h"
class Scene4 : public Scene
{
public:
	Scene4(std::string name) : Scene(std::move(name)) {}
	void init() override;
	void update(double dt) override;
	void keyPress(unsigned char key, const physx::PxTransform& cameraTransform) override;
private:
	void generateSpringDemo();
	void generateBuoyancyDemo();
};

