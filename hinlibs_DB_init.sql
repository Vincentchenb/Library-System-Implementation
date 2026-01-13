-- drop all table if exists
DROP TABLE IF EXISTS holds;
DROP TABLE IF EXISTS loans;
DROP TABLE IF EXISTS items;
DROP TABLE IF EXISTS users;

-- Users
CREATE TABLE IF NOT EXISTS users
(
    id      INTEGER PRIMARY KEY AUTOINCREMENT,
    name    TEXT NOT NULL UNIQUE,
    type    INTEGER NOT NULL      -- 0 = Patron 1 = Librarian 2 = Admin
);

-- Items
CREATE TABLE IF NOT EXISTS items
(
    id              INTEGER PRIMARY KEY AUTOINCREMENT,
    title           TEXT NOT NULL,
    creator         TEXT,
    type            INTEGER NOT NULL,
    status          INTEGER NOT NULL,
    dewey            TEXT,   -- Non-fiction
    issue_number     TEXT,   -- Magazine
    publication_date TEXT,   -- "YYYY-MM-DD"
    genre            TEXT,   -- Movie / Game
    rating           TEXT,   -- Movie / Game
    due_date         TEXT    -- "YYYY-MM-DD" or NULL
);

-- Loans
CREATE TABLE IF NOT EXISTS loans
(
    id           INTEGER PRIMARY KEY AUTOINCREMENT,
    patron_id    INTEGER NOT NULL,
    item_id      INTEGER NOT NULL,
    checkout_date TEXT NOT NULL,   -- "YYYY-MM-DD"
    due_date      TEXT NOT NULL,   -- "YYYY-MM-DD"
    FOREIGN KEY (patron_id) REFERENCES users(id),
    FOREIGN KEY (item_id)   REFERENCES items(id)
);

-- Holds
CREATE TABLE IF NOT EXISTS holds
(
    id          INTEGER PRIMARY KEY AUTOINCREMENT,
    patron_id   INTEGER NOT NULL,
    item_id     INTEGER NOT NULL,
    position    INTEGER NOT NULL,       -- 1,2,3,...
    created_at  TEXT NOT NULL,          -- "YYYY-MM-DD HH:MM:SS"
    FOREIGN KEY (patron_id) REFERENCES users(id),
    FOREIGN KEY (item_id)   REFERENCES items(id)
);

-- insert all initial system data
INSERT INTO users (id, name, type) VALUES
(1, 'Patron_01', 0),
(2, 'Patron_02', 0),
(3, 'Patron_03', 0),
(4, 'Patron_04', 0),
(5, 'Patron_05', 0),
(6, 'Librarian', 1),
(7, 'Admin_00', 2);

INSERT INTO items 
(
    id, title, creator, type, status,
    dewey, issue_number, publication_date,
    genre, rating, due_date
) VALUES
    -- Fiction, id 1-5
    (1, 'Fiction_01', 'Auth_F_01', 0, 0, NULL, NULL, NULL, NULL, NULL, NULL),
    (2, 'Fiction_02', 'Auth_F_02', 0, 0, NULL, NULL, NULL, NULL, NULL, NULL),
    (3, 'Fiction_03', 'Auth_F_03', 0, 0, NULL, NULL, NULL, NULL, NULL, NULL),
    (4, 'Fiction_04', 'Auth_F_04', 0, 0, NULL, NULL, NULL, NULL, NULL, NULL),
    (5, 'Fiction_05', 'Auth_F_05', 0, 0, NULL, NULL, NULL, NULL, NULL, NULL),

    -- Non-Fiction, id 6-10
    (6, 'NonFic_01', 'Auth_NF_01', 1, 0, '111.11', NULL, NULL, NULL, NULL, NULL),
    (7, 'NonFic_02', 'Auth_NF_02', 1, 0, '222.11', NULL, NULL, NULL, NULL, NULL),
    (8, 'NonFic_03', 'Auth_NF_03', 1, 0, '333.11', NULL, NULL, NULL, NULL, NULL),
    (9, 'NonFic_04', 'Auth_NF_04', 1, 0, '114.11', NULL, NULL, NULL, NULL, NULL),
    (10, 'NonFic_05', 'Auth_NF_05', 1, 0, '514.11', NULL, NULL, NULL, NULL, NULL),

    -- Magazines, id 11-13
    (11, 'Mag_01', 'Auth_Mag_01', 2, 0, NULL, 'IssuNum_01', '2021-01-01', NULL, NULL, NULL),
    (12, 'Mag_02', 'Auth_Mag_02', 2, 0, NULL, 'IssuNum_02', '2023-03-03', NULL, NULL, NULL),
    (13, 'Mag_03', 'Auth_Mag_03', 2, 0, NULL, 'IssuNum_03', '2025-11-12', NULL, NULL, NULL),

    -- Movies, id 14-16, genre + rating
    (14, 'Movie_01', 'Auth_Mov_01', 3, 0, NULL, NULL, NULL, 'Sci-Fi', 'PG-13', NULL),
    (15, 'Movie_02', 'Auth_Mov_02', 3, 0, NULL, NULL, NULL, 'Not Sci-Fi', 'PG-16', NULL),
    (16, 'Movie_03', 'Auth_Mov_03', 3, 0, NULL, NULL, NULL, 'Not Not Sci-Fi', 'R', NULL),

    -- Video games, id 17-20
    (17, 'Game_01', 'Auth_Game_01', 4, 0, NULL, NULL, NULL, 'Genre_game_01', 'Game_rating_01', NULL),
    (18, 'Game_02', 'Auth_Game_02', 4, 0, NULL, NULL, NULL, 'Genre_game_02', 'Game_rating_02', NULL),
    (19, 'Game_03', 'Auth_Game_03', 4, 0, NULL, NULL, NULL, 'Genre_game_03', 'Game_rating_01', NULL),
    (20, 'Game_04', 'Auth_Game_04', 4, 0, NULL, NULL, NULL, 'Genre_game_04', 'Game_rating_02', NULL);

