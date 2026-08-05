N = int(input())
for _ in range(N):
  lst = list(map(int,input().split()))
  n = lst[0]
  ave = sum(lst[1:])/n
  cnt = 0

  for i in lst[1:]:
    if i>ave:
      cnt+=1

  result = (cnt/n)*100
  print("{:.3f}".format(result)+"%")
