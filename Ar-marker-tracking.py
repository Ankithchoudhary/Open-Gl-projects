import cv2
import mediapipe as mp
import numpy as np

# Initialize MediaPipe Hand Tracking
mp_hands = mp.solutions.hands
hands = mp_hands.Hands(
    static_image_mode=False,
    max_num_hands=1,
    min_detection_confidence=0.7
)

mp_draw = mp.solutions.drawing_utils

# Start Webcam
cap = cv2.VideoCapture(0)

while True:

    ret, frame = cap.read()

    if not ret:
        break

    frame = cv2.flip(frame,1)

    rgb = cv2.cvtColor(frame, cv2.COLOR_BGR2RGB)

    results = hands.process(rgb)

    h, w, c = frame.shape

    if results.multi_hand_landmarks:

        for hand_landmarks in results.multi_hand_landmarks:

            mp_draw.draw_landmarks(
                frame,
                hand_landmarks,
                mp_hands.HAND_CONNECTIONS
            )

            # Get index finger tip
            landmark = hand_landmarks.landmark[8]

            cx = int(landmark.x * w)
            cy = int(landmark.y * h)

            # AR Object (virtual cube marker)
            size = 60

            top_left = (cx-size, cy-size)
            bottom_right = (cx+size, cy+size)

            cv2.rectangle(
                frame,
                top_left,
                bottom_right,
                (0,255,255),
                3
            )

            cv2.putText(
                frame,
                "AR Marker",
                (cx-40, cy-70),
                cv2.FONT_HERSHEY_SIMPLEX,
                0.7,
                (0,255,255),
                2
            )

    cv2.imshow("AR Marker Tracking", frame)

    if cv2.waitKey(1) & 0xFF == 27:
        break

cap.release()
cv2.destroyAllWindows()