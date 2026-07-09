#include"pipe.h"

void Pipe::getInterfaces(bool out[6]) const {
	//设定初始状态下接口
	for (int i = 0; i < 6; i++) out[i] = false;
	switch (type) {
		//直管
	case PipeType::STRAIGHT:
		out[(int)Direction::RIGHT] = true;
		out[(int)Direction::LEFT] = true;
		break;
		//L管
	case PipeType::L_BEND:
		out[(int)Direction::RIGHT] = true;
		out[(int)Direction::UP] = true;
		break;
		//T管


	}
}