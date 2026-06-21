#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

// Struktur Node untuk merepresentasikan Folder
struct FolderNode {
    string name;
    FolderNode* parent;
    vector<FolderNode*> children;

    FolderNode(string name, FolderNode* parent = nullptr) {
        this->name = name;
        this->parent = parent;
    }
};

class FolderSystem {
private:
    FolderNode* root;

    // Helper: Mencari folder secara rekursif (Preorder)
    FolderNode* findFolderHelper(FolderNode* current, const string& name) {
        if (current == nullptr) return nullptr;
        if (current->name == name) return current;

        for (FolderNode* child : current->children) {
            FolderNode* found = findFolderHelper(child, name);
            if (found != nullptr) return found;
        }
        return nullptr;
    }

    // Helper: Menghitung jumlah folder secara rekursif
    int countFoldersHelper(FolderNode* current) {
        if (current == nullptr) return 0;
        int count = 1; // Hitung node saat ini
        for (FolderNode* child : current->children) {
            count += countFoldersHelper(child);
        }
        return count;
    }

    // Helper: Menghapus seluruh sub-tree (Postorder deletion untuk free memory)
    void clearTree(FolderNode* current) {
        if (current == nullptr) return;
        for (FolderNode* child : current->children) {
            clearTree(child);
        }
        delete current;
    }

public:
    FolderSystem(string rootName) {
        root = new FolderNode(rootName);
    }

    ~FolderSystem() {
        clearTree(root);
    }

    FolderNode* getRoot() { return root; }

    // 1. Membuat Folder Baru
    bool createFolder(const string& parentName, const string& newFolderName) {
        FolderNode* parent = findFolderHelper(root, parentName);
        if (parent == nullptr) {
            cout << "Error: Folder induk '" << parentName << "' tidak ditemukan.\n";
            return false;
        }
        
        // Validasi: Cek apakah nama folder sudah ada di dalam parent yang sama
        for (FolderNode* child : parent->children) {
            if (child->name == newFolderName) {
                cout << "Error: Folder dengan nama '" << newFolderName << "' sudah ada di dalam '" << parentName << "'.\n";
                return false;
            }
        }

        FolderNode* newFolder = new FolderNode(newFolderName, parent);
        parent->children.push_back(newFolder);
        cout << "Sukses: Folder '" << newFolderName << "' berhasil dibuat di dalam '" << parentName << "'.\n";
        return true;
    }

    // 2. Menghapus Folder
    bool deleteFolder(const string& name) {
        if (name == root->name) {
            cout << "Error: Root folder tidak dapat dihapus.\n";
            return false;
        }

        FolderNode* target = findFolderHelper(root, name);
        if (target == nullptr) {
            cout << "Error: Folder '" << name << "' tidak ditemukan.\n";
            return false;
        }

        FolderNode* parent = target->parent;
        // Hapus target dari list children milik parent
        auto it = find(parent->children.begin(), parent->children.end(), target);
        if (it != parent->children.end()) {
            parent->children.erase(it);
        }

        // Hapus folder beserta seluruh isinya (rekursif)
        clearTree(target);
        cout << "Sukses: Folder '" << name << "' beserta seluruh isinya berhasil dihapus.\n";
        return true;
    }

    // 3. Menampilkan Struktur Direktori (Hierarki OS)
    void displayHierarchy(FolderNode* current, string indent = "", bool isLast = true) {
        if (current == nullptr) return;

        cout << indent;
        if (current == root) {
            cout << current->name << "\n";
        } else {
            cout << (isLast ? "+-- " : "|-- ") << current->name << "\n";
            indent += (isLast ? "    " : "|   ");
        }

        for (size_t i = 0; i < current->children.size(); ++i) {
            bool lastChild = (i == current->children.size() - 1);
            displayHierarchy(current->children[i], indent, lastChild);
        }
    }

    // 4. Mencari Folder Tertentu
    void searchFolder(const string& name) {
        FolderNode* found = findFolderHelper(root, name);
        if (found != nullptr) {
            cout << "Pencarian: Folder '" << name << "' ditemukan!\n";
            printPath(name);
        } else {
            cout << "Pencarian: Folder '" << name << "' TIDAK ditemukan.\n";
        }
    }

    // 5. Menghitung Jumlah Folder
    int getTotalFolders() {
        return countFoldersHelper(root);
    }

    // 6. Menampilkan Path Lengkap
    void printPath(const string& name) {
        FolderNode* target = findFolderHelper(root, name);
        if (target == nullptr) {
            cout << "Error: Folder tidak ditemukan untuk melacak path.\n";
            return;
        }

        vector<string> path;
        FolderNode* current = target;
        while (current != nullptr) {
            path.push_back(current->name);
            current = current->parent;
        }

        // Balik urutan dari Root -> Target
        cout << "Path: ";
        for (int i = path.size() - 1; i >= 0; --i) {
            cout << path[i];
            if (i > 0) cout << " / ";
        }
        cout << "\n";
    }

    // Traversal: Preorder (Root -> Anak-anak)
    void traversePreorder(FolderNode* current) {
        if (current == nullptr) return;
        cout << current->name << " -> ";
        for (FolderNode* child : current->children) {
            traversePreorder(child);
        }
    }

    // Traversal: Postorder (Anak-anak -> Root)
    void traversePostorder(FolderNode* current) {
        if (current == nullptr) return;
        for (FolderNode* child : current->children) {
            traversePostorder(child);
        }
        cout << current->name << " -> ";
    }
};

int main() {
    // Inisialisasi sistem folder dengan Root bernama "C:"
    FolderSystem fs("C:");

    cout << "=== ISI AWAL DIREKTORI ===\n";
    // Membuat beberapa folder
    fs.createFolder("C:", "Program Files");
    fs.createFolder("C:", "Users");
    fs.createFolder("C:", "Windows");
    
    fs.createFolder("Program Files", "Git");
    fs.createFolder("Program Files", "Adobe");
    fs.createFolder("Users", "Budi");
    fs.createFolder("Budi", "Documents");
    fs.createFolder("Budi", "Downloads");
    fs.createFolder("Windows", "System32");

    cout << "\n=== TAMPILAN HIERARKI DIREKTORI ===\n";
    fs.displayHierarchy(fs.getRoot());

    cout << "\n=== INFORMASI & PENCARIAN ===\n";
    cout << "Total seluruh folder: " << fs.getTotalFolders() << "\n";
    fs.searchFolder("Documents");
    fs.searchFolder("MobileLegend"); // Folder fiktif

    cout << "\n=== IMPLEMENTASI TRAVERSAL ===\n";
    cout << "Preorder Traversal  : ";
    fs.traversePreorder(fs.getRoot());
    cout << "END\n";

    cout << "Postorder Traversal : ";
    fs.traversePostorder(fs.getRoot());
    cout << "END\n";

    cout << "\n=== PROSES PENGHAPUSAN FOLDER (Users) ===\n";
    fs.deleteFolder("Users");

    cout << "\n=== HIERARKI TERBARU SETELAH DIHAPUS ===\n";
    fs.displayHierarchy(fs.getRoot());
    cout << "Total seluruh folder sekarang: " << fs.getTotalFolders() << "\n";

    return 0;
}