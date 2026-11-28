import cv2

# Replace with the IP address shown on your phone
# Note: Add '/video' at the end for the MJPEG stream
url = "http://10.136.150.130:8080/video"

cap = cv2.VideoCapture(url)

while True:
    ret, frame = cap.read()
    
    if not ret:
        print("Failed to grab frame. Check your URL or Wi-Fi connection.")
        break

    cv2.imshow('Phone Webcam Feed', frame)

    # Press 'q' to quit
    if cv2.waitKey(1) & 0xFF == ord('q'):
        break

cap.release()
cv2.destroyAllWindows()