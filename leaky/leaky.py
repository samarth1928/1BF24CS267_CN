bucket_size = int(input("Enter bucket size: "))
output_rate = int(input("Enter output rate: "))
n = int(input("Enter no. of packets: "))

stored = 0

for i in range(1, n + 1):
    packet = int(input(f"\nEnter packet size {i}: "))
    print("Packet size:", packet)

    if stored + packet <= bucket_size:
        stored += packet
        print("Packet accepted")

        sent = min(stored, output_rate)
        stored -= sent

        print("Packets sent:", sent)
        print("Bytes remaining in bucket:", stored)

    else:
        print("Bucket overflowed! Packet rejected")

# Send remaining packets after all arrivals
while stored > 0:
    sent = min(stored, output_rate)
    stored -= sent

    print("\nPackets sent:", sent)
    print("Bytes remaining:", stored)
