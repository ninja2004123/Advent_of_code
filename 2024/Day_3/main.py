import re

file = open("input.txt", 'r')
equation = file.read()

all_occurences = re.findall("(mul\(\d{1,3},\d{1,3}\))|(do\(\))|(don't\(\))", equation)
sum_1 = 0
sum_2 = 0
should_add = True
for i in all_occurences:
    if i[1] == "do()":
        should_add = True
    elif i[2] == "don't()":
        should_add = False

    i = i[0]
    nums = re.findall("\d{1,3}", i)
    if i:
        sum_1 += (int(nums[0]) * int(nums[-1]))
        if should_add:
            sum_2 += (int(nums[0]) * int(nums[-1]))

print("Part 1:", sum_1)
print("Part 2:", sum_2)
