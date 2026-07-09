#include"pipe.h"
//定义管道接口方向
void Pipe::getInterfaces(bool out[6]) const {
	//设定初始状态下接口
	for (int i = 0; i < 6; i++) out[i] = false;
	switch (type) {
        //空格
	case PipeType::EMPTY:     
		break;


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
	case PipeType::T_JUNC:
		out[(int)Direction::RIGHT] = true;
		out[(int)Direction::LEFT] = true;
		out[(int)Direction::UP] = true;
		break;


		//十字
	case PipeType::CROSS:
		out[(int)Direction::RIGHT] = true;
		out[(int)Direction::LEFT] = true;
		out[(int)Direction::FRONT] = true;
		out[(int)Direction::BACK] = true;
		break;


		//终端
	case PipeType::TERMINAL:
		out[(int)Direction::RIGHT] = true;
		break;
	}

	//绕y轴旋转yRotation次 自上往下看绕y轴逆时针旋转90度
	for (int r = 0; r < yRotation; r++) {
		bool tmp = out[(int)Direction::RIGHT];
		out[(int)Direction::RIGHT] = out[(int)Direction::FRONT];
		out[(int)Direction::FRONT] = out[(int)Direction::LEFT];
		out[(int)Direction::LEFT] = out[(int)Direction::BACK];
		out[(int)Direction::BACK] = tmp;
	}

	//绕x轴旋转xRotation次  自右往左看绕x轴顺时针旋转90度
	for (int r = 0; r < xRotation; r++) {
		bool tmp = out[(int)Direction::UP];
		out[(int)Direction::UP] = out[(int)Direction::FRONT];
		out[(int)Direction::FRONT]=out[(int)Direction::DOWN];
		out[(int)Direction::DOWN]=out[(int)Direction::BACK];
		out[(int)Direction::BACK] = tmp;
	}
}