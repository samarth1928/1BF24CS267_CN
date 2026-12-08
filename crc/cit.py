def crc(data, key):
    n = len(key)
    data = list(data)

    for i in range(len(data) - n + 1):
        if data[i] == '1':
            for j in range(n):
                data[i+j] = str(int(data[i+j]) ^ int(key[j]))

    return ''.join(data[-(n-1):])


data = input("Enter data: ")
key = input("Enter generator: ")

remainder = crc(data + '0' * (len(key)-1), key)

print("CRC:", remainder)

codeword = data + remainder
print("Transmitted data:", codeword)

received = input("Enter received data: ")

result = crc(received, key)

if '1' in result:
    print("Error detected")
else:
    print("No error detected")