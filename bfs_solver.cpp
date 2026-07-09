#include"bfs_solver.h"
#include<queue>
bool SolveBFS(LevelData& level) {
	struct MoveDirection { int layer, row, col; Direction dir; };
	const MoveDirection dirs[6] = {
		{1,0,0,Direction::UP},
		{-1, 0, 0, Direction::DOWN  },
		{ 0, 1, 0, Direction::FRONT },
		{ 0,-1, 0, Direction::BACK  },
		{ 0, 0, 1, Direction::RIGHT },
		{ 0, 0,-1, Direction::LEFT  }
	};
	//layer(Y）row(Z) col(X) 
	
	//重置初始状态
	for (int l = 0; l < level.depth; l++)
		for (int r = 0; r < level.height; r++)
			for (int c = 0; c < level.width; c++)
				level.cells[l][r][c].isConnected = false;

	std::queue<GridPos> q;
	//从水源出发
	q.push(level.source);
	level.cells[level.source.layer][level.source.row][level.source.col].isConnected = true;

	while (!q.empty()) {
		auto cur = q.front();
		q.pop();

		GridPos np;
		for (const auto& d : dirs) {
			//坐标计算
			np.layer = cur.layer + d.layer;
			np.row = cur.row + d.row;
			np.col = cur.col + d.col;


			//越界检查
			if (np.layer<0 || np.layer>level.depth - 1 || np.row<0 || np.row>level.height - 1 || np.col<0 || np.col>level.width - 1)
				continue;


			//是否为管道
			if (!isPipe(level.cells[np.layer][np.row][np.col].type))
				continue;


			//连通性处理
			//避免冗余
			if (level.cells[np.layer][np.row][np.col].isConnected)
				continue;

			//对应接口是否连通
			else {
				bool out[6],in[6];
				level.cells[cur.layer][cur.row][cur.col].getInterfaces(out);
				level.cells[np.layer][np.row][np.col].getInterfaces(in);
				Direction dir = d.dir;
				Direction oppdir = oppositeDir(dir);
				if (out[(int)dir] && in[(int)oppdir]) {
					level.cells[np.layer][np.row][np.col].isConnected = true;
					q.push(np);
				}

			}
		}

	}
	//判断是否通关
	for (const auto& t : level.terminals) {
		if (!level.cells[t.layer][t.row][t.col].isConnected) return false;
	}
   
	return true;
}
