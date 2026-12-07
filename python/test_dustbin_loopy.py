
import tensorflow as tf
import numpy as np
from PIL import Image
from tensorflow.keras.applications.mobilenet_v2 import preprocess_input
import urllib.request, os, time
import socket
import time

loopy =10
ESP32_IP = "192.168.10.4"
PORT= 8080
i=0
folder = os.path.dirname(os.path.abspath(__file__))

while (i<loopy):
    # input("Press Enter to take a photo (Ctrl+C to quit)...")
    data = urllib.request.urlopen("http://192.168.10.10/capture", timeout=10).read()
    name = os.path.join(folder, f"kachra.jpg")
    with open(name, "wb") as f:
        f.write(data)
    print("Saved:", name)


    # Load model
    model = tf.keras.models.load_model("waste_classifier_mwcd.keras")

    class_names = [
        "background",
        "glass",
        "organic",
        "paper",
        "plastic"
    ]

    class_to_integer = {
        "background": 0,
        "paper": 1,
        "plastic": 2,
        "glass": 3,
        "organic": 4
    }

    # Load AVIF image and convert to RGB
    img = Image.open("kachra.jpg").convert("RGB")

    # Resize image
    img = img.resize((224, 224))

    # Convert to NumPy array
    img = np.array(img)

    # Add batch dimension
    img = np.expand_dims(img, axis=0)

    # Preprocess for MobileNetV2
    img = preprocess_input(img)

    # Predict
    probabilities = model.predict(img, verbose=0)[0]

    index = np.argmax(probabilities)
    predicted_class = class_names[index]
    confidence = float(probabilities[index]) * 100

    output = class_to_integer[predicted_class]

    print("\n========== MODEL TEST ==========")
    print("Predicted class:", predicted_class)
    print("Confidence:", round(confidence, 2), "%")
    print("Integer output:", output)

    print("\nAll probabilities:")

    for name, probability in zip(class_names, probabilities):
        print(f"{name:12}: {probability * 100:.2f}%")

    print("================================")

    with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as s:
        s.connect((ESP32_IP, PORT))
        print(f"Connected to ESP32 at {ESP32_IP}:{PORT}")
        
        print("[RECEIVED]:", s.recv(1024).decode().strip())
        
        s.sendall((str(class_to_integer[predicted_class]).encode()))
        print("sent: ",predicted_class)
        
        i+=1
        
        time.sleep(10)