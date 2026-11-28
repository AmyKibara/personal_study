import logging
logger1 = logging.getLogger('__kitana__')#or __name__ for loggerhelp
logger1.propagate = False
logger1.info("i'm a helper")
logger1.error("nooo!")
logger2 = logging.getLogger("__sanjay__")
logger2.propagate = False#before messages and after creation, now wont print in the main py 
logger2.critical("critical")
logger2.debug("degubing")

logger3 = logging.getLogger("lunaria")
#creating handlers
streamer = logging.StreamHandler()
filer = logging.FileHandler('filer.log')
#setting levels
streamer.setLevel(logging.WARNING)
filer.setLevel(logging.ERROR)
#formatting
formater = logging.Formatter('%(name)s -- %(levelname)s -- %(message)s')#defining format
streamer.setFormatter(formater)
filer.setFormatter(formater)
logger3.addHandler(streamer)
logger3.addHandler(filer)
logger3.warning("warning time")
logger3.error("error time")
