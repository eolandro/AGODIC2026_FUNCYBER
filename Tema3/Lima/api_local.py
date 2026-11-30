#API local


import os
import requests
os.environ['REQUESTS_CA_BUNDLE'] = 'C:\\pio_hola\\webapi\\cert\\rootCA.pem'

from bottle import post, request, run

@post('/guardarTemperatura') # or @route('/login', method')
def guardarTemperatura():
	print(request.json)
	requests.post('https://138.68.46.218:6666/isensor', json=request.json)
	
	return {"R":200}

if __name__ == '__main__':
	run(host='0.0.0.0', port=8080, debug=True, server="waitress")
