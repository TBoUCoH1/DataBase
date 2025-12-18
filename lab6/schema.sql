DROP TABLE IF EXISTS editions CASCADE;
DROP TABLE IF EXISTS works CASCADE;
DROP TABLE IF EXISTS publishers CASCADE;
DROP TABLE IF EXISTS authors CASCADE;
DROP TABLE IF EXISTS schools CASCADE;

-- 1. Создание таблиц
CREATE TABLE schools (
    id SERIAL PRIMARY KEY,
    name VARCHAR(100) NOT NULL,
    era VARCHAR(50) 
);

CREATE TABLE authors (
    id SERIAL PRIMARY KEY,
    name VARCHAR(100) NOT NULL,
    birth_year INT,
    school_id INT REFERENCES schools(id) ON DELETE SET NULL
);

CREATE TABLE publishers (
    id SERIAL PRIMARY KEY,
    name VARCHAR(100) NOT NULL,
    city VARCHAR(50)
);

CREATE TABLE works (
    id SERIAL PRIMARY KEY,
    title VARCHAR(200) NOT NULL,
    year_written INT,
    author_id INT REFERENCES authors(id) ON DELETE CASCADE
);

CREATE TABLE editions (
    id SERIAL PRIMARY KEY,
    work_id INT REFERENCES works(id) ON DELETE CASCADE,
    publisher_id INT REFERENCES publishers(id) ON DELETE CASCADE,
    publish_year INT,
    isbn VARCHAR(20)
);

-- 2. Наполнение данными
INSERT INTO schools (name, era) VALUES 
('German Idealism', 'Modern'),
('Stoicism', 'Antiquity'),
('Existentialism', 'Modern');

INSERT INTO authors (name, birth_year, school_id) VALUES 
('Immanuel Kant', 1724, 1),
('G.W.F. Hegel', 1770, 1),
('Marcus Aurelius', 121, 2),
('Jean-Paul Sartre', 1905, 3);

INSERT INTO works (title, year_written, author_id) VALUES 
('Critique of Pure Reason', 1781, 1),
('Phenomenology of Spirit', 1807, 2),
('Meditations', 180, 3),
('Being and Nothingness', 1943, 4);

INSERT INTO publishers (name, city) VALUES 
('Oxford University Press', 'Oxford'),
('Suhrkamp', 'Berlin'),
('Gallimard', 'Paris');

INSERT INTO editions (work_id, publisher_id, publish_year, isbn) VALUES 
(1, 1, 1998, '978-0198'),
(1, 2, 1970, '3-518-01'),
(2, 1, 1977, '978-0199'),
(4, 3, 1943, '2-07-020');

