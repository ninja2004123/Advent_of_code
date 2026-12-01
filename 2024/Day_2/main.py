
part1_count = 0
part2_count = 0
while True:
    line = input()
    if line == 'S':
        break

    nums = line.split()
    nums = [int(i) for i in nums]

    mistakes = 0
    if nums[1] > nums[0]: 
        for i in range(1,len(nums)):
            if nums[i] < nums[i-1] or nums[i] - nums[i-1] > 3 or nums[i] - nums[i-1] < 1:
                mistakes += 1
    else:
        for i in range(1, len(nums)):
            if nums[i] > nums[i-1] or nums[i-1] - nums[i] > 3 or nums[i-1] - nums[i] < 1:
                mistakes += 1
                
    if mistakes == 0:
        part1_count += 1

    if mistakes <= 1:
        part2_count += 1

print("Part 1:", part1_count)
print("Part 2:", part2_count)