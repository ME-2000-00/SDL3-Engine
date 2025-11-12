#pragma once

#include "MeshData.h"
#include <iostream>
#include <vector>
#include <memory>

class MeshDataHandeler {
public:
	int add_meshData(std::unique_ptr<MeshData> mesh);
	bool remove_meshData(int index);
	int get_meshData_id(const MeshData* mesh);

	const std::vector<std::unique_ptr<MeshData>>& get_meshData() const { return meshData; };
private:
	std::vector<std::unique_ptr<MeshData>> meshData;
};