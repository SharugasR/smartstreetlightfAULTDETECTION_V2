from flask import Flask, request, jsonify
from flask_cors import CORS

app = Flask(__name__)
CORS(app)  # Enable CORS for frontend access

# Store both analog values and intensity (0–100%)
last_status = {
    "value1": 0,
    "value2": 0,
    "intensity1": 0,
    "intensity2": 0
}

@app.route('/')
def home():
    return "✅ Backend Running"

@app.route('/update', methods=['POST'])
def update_status():
    global last_status
    # Get analog LDR values from ESP32
    last_status['value1'] = int(request.form.get('value1', 0))
    last_status['value2'] = int(request.form.get('value2', 0))
    
    # Get intensity values from ESP32 (already mapped from 0–100)
    last_status['intensity1'] = int(request.form.get('intensity1', 0))
    last_status['intensity2'] = int(request.form.get('intensity2', 0))
    
    print("✅ Data updated:", last_status)
    return "Updated", 200

@app.route('/status', methods=['GET'])
def get_status():
    return jsonify(last_status)

if __name__ == '__main__':
    app.run(host='0.0.0.0', port=5000, debug=True)
