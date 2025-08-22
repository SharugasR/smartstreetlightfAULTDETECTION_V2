from flask import Flask, request, jsonify
from flask_cors import CORS

app = Flask(__name__)
CORS(app)  # Enable CORS for frontend access

# Only 2 values now, since Light 3 is removed
last_status = {
    "value1": 0,
    "value2": 0
}

@app.route('/')
def home():
    return "Backend Running"

@app.route('/update', methods=['POST'])
def update_status():
    global last_status
    last_status['value1'] = int(request.form.get('value1', 0))
    last_status['value2'] = int(request.form.get('value2', 0))
    return "Updated", 200

@app.route('/status', methods=['GET'])
def get_status():
    return jsonify(last_status)

if __name__ == '__main__':
    app.run(host='0.0.0.0', port=5000, debug=True)
