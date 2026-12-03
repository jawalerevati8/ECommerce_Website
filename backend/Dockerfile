FROM gcc:14

WORKDIR /app

COPY backend/ ./backend/
COPY frontend/ ./frontend/

RUN g++ -std=c++17 backend/main.cpp -o ecommerce -pthread

EXPOSE 8080

CMD ["./ecommerce"]
