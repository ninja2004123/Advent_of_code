def try_to_solve(test, nums, index, sum):
    if (sum > test):
        return 0
    
    if (index == len(nums)):
        return (sum if sum == test else 0)
    
    return max(try_to_solve(test, nums, index+1, sum + nums[index]),
                try_to_solve(test, nums, index+1, sum * nums[index]),
                try_to_solve(test, nums, index+1, int((str(sum) + str(nums[index])))))

result = 0
while True:
    line = input()
    if line == "S":
        break


    test = int(line.split(":")[0])

    nums = [int(num) for num in line.split(" ")[1:]]

    result += try_to_solve(test, nums, 1, nums[0])


print(result)