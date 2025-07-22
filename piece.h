#ifndef PIECE_H
#define PIECE_H

class Board; // Forward declaration to avoid circular dependency

class Piece {
protected:
    bool isWhite; // Color of the piece (true = white, false = black)
    
public:
    // Constructor
    explicit Piece(bool isWhite);
    
    // Virtual destructor (essential for polymorphism)
    virtual ~Piece() = default;
    
    // Getter for piece color
    bool getIsWhite() const;
    
    // Pure virtual methods - each piece must implement these
    virtual char getSymbol() const = 0;
    virtual bool canMove(const Board& board, int fromRow, int fromCol, 
                        int toRow, int toCol) const = 0;
    virtual Piece* clone() const = 0;
    
    // Helper method to check if a position is within board bounds
    static bool isValidPosition(int row, int col);
};

#endif
