run:
	g++ -g -O0 main.cpp -o app

valgrind:
# 	valgrind ./app
	valgrind --leak-check=full ./app

# Full Leak Report
full-report:
	valgrind --leak-check=full --show-leak-kinds=all ./app

# Track Origin of Errors
origin:
	valgrind --track-origins=yes ./app

# Summary Only
summary:
	valgrind --leak-check=summary ./app