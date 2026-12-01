import re

file = open("input.txt", 'r')


grid = []
for line in file.readlines():
    grid.append("OOOO" + line.strip() + "OOOO")
grid.insert(0, "O" * len(grid[0]))
grid.insert(0, "O" * len(grid[0]))
grid.insert(0, "O" * len(grid[0]))
grid.insert(0, "O" * len(grid[0]))

grid.append("O" * len(grid[0]))
grid.append("O" * len(grid[0]))
grid.append("O" * len(grid[0]))
grid.append("O" * len(grid[0]))

occurances = 0
for i in range(len(grid)):
    for j in range(len(grid[0])):
        """
        try:
            column = grid[i][j] + grid[i+1][j] + grid[i+2][j] + grid[i+3][j]
            if column == "XMAS" or column == "SAMX":
                occurances += 1
        except:
            pass

        try:
            row = grid[i][j] + grid[i][j+1] + grid[i][j+2] + grid[i][j+3]
            if row == "XMAS" or row == "SAMX":
                occurances += 1
        except:
            pass

        try:
            diagonal = grid[i][j] + grid[i+1][j+1] + grid[i+2][j+2] + grid[i+3][j+3]
            if diagonal== "XMAS" or diagonal == "SAMX":
                occurances += 1
        except:
            pass

        try:
            diagonal2 = grid[i][j+3] + grid[i+1][j+3-1] + grid[i+2][j+3-2] + grid[i+3][j+3-3]
            if diagonal2 == "XMAS" or diagonal2 == "SAMX":
                occurances += 1
        except:
            pass
        """

        try:
            diagonal = grid[i][j] + grid[i+1][j+1] + grid[i+2][j+2]
            second_diagonal = grid[i][j+2] + grid[i+1][j+1] + grid[i+2][j]
            if (diagonal == "MAS" or diagonal == "SAM") and (second_diagonal == "MAS" or second_diagonal == "SAM"):
                occurances += 1
        except:
            pass


print(occurances)