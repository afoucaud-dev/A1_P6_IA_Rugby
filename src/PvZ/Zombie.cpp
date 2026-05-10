#include "Zombie.h"
#include <iostream>

using namespace std;

void Zombie::OnCollision(Entity* collidedWith) {
	cout << "collision" << endl;
	plife--;
}

void Zombie::OnInitialize(){
	
	SetDirection(-1, 0, 100);
}

void Zombie::OnUpdate() {
	if (plife <= 0) {
		Destroy();
	}
}