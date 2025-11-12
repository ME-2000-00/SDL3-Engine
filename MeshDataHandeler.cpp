#include "MeshDataHandeler.h"
#include "MeshData.h"




// make it return a pointer(meshData*) to the mesh data in the meshData vector  or return an id(int) to get the mesh data from the vector later on
int MeshDataHandeler::add_meshData(std::unique_ptr<MeshData> mesh) {

	meshData.push_back(std::move(mesh));

	const MeshData* ptr = meshData.back().get();

	return static_cast<int>(meshData.size() - 1);
}


bool MeshDataHandeler::remove_meshData(int index) {
	// returns false if index is less than 0 or more than the vector meshData size
	if (index < 0 || index >= static_cast<int>(meshData.size()))
		return false;


	// deletes the mesh by index
	meshData.erase(meshData.begin() + index);

	return true;
}


int MeshDataHandeler::get_meshData_id(const MeshData* mesh) {

	for (size_t i = 0; i < meshData.size(); ++i) {
		if (meshData[i].get() == mesh)  // compare pointer addresses
			return static_cast<int>(i);
	}

	return -1; // not found
}
