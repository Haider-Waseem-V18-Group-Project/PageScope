FROM node:24-slim
RUN apt-get update && apt-get install -y gcc libc6-dev make
WORKDIR /app
COPY . .
RUN npm ci --omit=dev
RUN cd frontend && npm ci && npm run build
RUN make
CMD ["sh", "-c", "npm run setup-db && npm start"]
