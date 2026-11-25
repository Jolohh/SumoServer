import vectorLab as vct
a = [3,4,0]
b = [6,10,0]
#b = [-4,3,0]

c = vct.vectorialProduct(a,b)
print(c)

d = vct.vectorialRoughNorm(c)
print(d)
e = vct.vectorialNorm(c)
print(e)