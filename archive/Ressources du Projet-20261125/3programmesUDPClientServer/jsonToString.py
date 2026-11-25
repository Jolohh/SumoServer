import json

dict = {}

dict[9] = [[4,6],[14,16],[24,26]]
dict[15] = [[34,36],[44,46],[54,56]]
dict[20] = [[64,66],[64,66],[64,66]]

print (dict)

tempString = json.dumps(dict)

print("tempString = ", tempString)

dict2 = json.loads(tempString)

print(dict2)

print(dict2['9'])
