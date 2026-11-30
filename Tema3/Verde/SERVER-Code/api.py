from bottle import route, run, post, request
from condb import CONNINFO
import psycopg

@route('/cakeisalie')
def cakeisale():
    return  {"Yes":"The cake is a Lie!!"}

@post('/isensor')
def isensor():
    query ="""
    INSERT INTO sensores (Equipo, Temperatura, FECHAHORA)
    VALUES (%s, %s, NOW());
    """
    if len(request.json) != 2:
       return {"R": "400"}
    with psycopg.connect(CONNINFO) as conn:
        with conn.cursor() as cur:
             cur.execute(query, request.json)
    return {"R":"200"}

run(host='0.0.0.0', port=6666,
    server="gunicorn",
    keyfile='../../certs/64.23.150.137-key.pem',
    certfile='../../certs/64.23.150.137.pem',
    debug = True
)