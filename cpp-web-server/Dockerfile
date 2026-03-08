# Start with an official lightweight Linux image pre-compiled with Alpine GCC
FROM alpine:latest

# Install the GNU Make tool inside the container
RUN apk add --no-cache make g++

# Create a working directory for the application inside the container
WORKDIR /app

# Copy the entire project to the new working directory
# Note: You should have a .dockerignore file to exclude local logs or build artifacts.
COPY . .

# Compile the native C++ web server using the provided Makefile
RUN make clean && make

# Create the logs folder to prevent startup errors
RUN mkdir -p logs

# Expose port (default Render port and our application port)
EXPOSE 8080

# Command to run the application when the container starts
CMD ["./server", "8080"]

