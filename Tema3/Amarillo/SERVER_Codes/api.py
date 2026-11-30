from bottle import route, run, post, request
from conndb import CONNINFO
import psycopg

@route('/cakeisalie')
def cakeisalie():
	return {"Yes": "The cake is a Lie!!"}


@post('/isensor')
def isensor():
	query = """
	INSERT INTO sensores
	VALUES (default,%s, %s, NOW());
	"""
	print("==>",request.json)
	print("=", type(request.json))
	if len(request.json) != 2:
		return {"R":"400"}
	print("-->",request.json)
	with psycopg.connect(CONNINFO) as conn:
		with conn.cursor() as cur:
			cur.execute(query, request.json)
	return {"R":"200"}


run(
	host='0.0.0.0',
	port=6666,
	server="gunicorn",
	keyfile='../../certs/78.12.15.237-key.pem',
	certfile='../../certs/78.12.15.237.pem',
	debug = True
)


