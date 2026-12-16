#include <iostream>
#include <fstream>
#include <vector>

int count_square_aligned(std::vector<std::string>& grid)
{
	// Count
	uint32_t squares{ 0 };

	int rows = static_cast<int>(grid.size());
	int cols = static_cast<int>(grid[0].size());

	// We assume grid[0] is not null
	for (int startRow = 0; startRow < rows; ++startRow)
	{
		for (int startCol = 0; startCol < cols; ++startCol)
		{
			for (int size = 1; size < std::min(rows - startRow, cols - startCol); ++size)
			{
				int endRow = startRow + size;
				int endCol = startCol + size;

				if (grid[startRow][startCol] == '#' &&
					grid[startRow][endCol] == '#' &&
					grid[endRow][startCol] == '#' &&
					grid[endRow][endCol] == '#')
				{
					squares++;
				}
			}
		}
	}

	return squares;
}


int count_square_rotated(std::vector<std::string>& grid)
{
	// Count
	uint32_t squares{ 0 };

	int rows = grid.size();
	int cols = grid[0].size();

	// We assume grid[0] is not null
	for (int startRow = 0; startRow < rows; ++startRow)
	{
		for (int startCol = 0; startCol < cols; ++startCol)
		{
			for (int width = 0; width < cols - startCol; ++width)
			{
				for (int height = 0; height < rows - startRow; ++height)
				{
					if (width == 0 || height == 0)
					{
						continue;
					}

					if (startRow + height >= rows || startRow + width >= rows || startRow + width + height >= rows ||
						startCol + width >= cols || startCol - height < 0 || startCol + width - height < 0 || startCol + width - height >= cols)
					{
						continue;
					}

					if (grid[startRow][startCol] == '#' &&
						grid[startRow + height][startCol + width] == '#' &&
						grid[startRow + width][startCol - height] == '#' &&
						grid[startRow + width + height][startCol + width - height] == '#')
					{
						squares++;
					}
				}
			}
		}
	}

	return squares;
}

int main()
{
	// Parse file
	std::vector<std::string> grid;
	std::ifstream file{ "input.txt" };

	if (!file.is_open())
	{
		std::cerr << "Can't open file" << std::endl;
		return EXIT_FAILURE;
	}

	std::string line;
	while (file >> line)
	{
		grid.push_back(line);
	}

	std::cout << "There are " << count_square_rotated(grid) + count_square_aligned(grid) << " squares (including " << count_square_aligned(grid) << " aligned and " <<
		count_square_rotated(grid) << " rotated)." << std::endl;
}