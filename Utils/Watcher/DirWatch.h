#ifndef DIRWATCH_H
#define DIRWATCH_H

#include <vector>
#include <dirent.h>
#include <queue>
#include <string>
#include <memory>
#include <stdexcept>

class Watcher {
public:
    enum class DirType {
        Folder,
        File
    };

private:
    DirType type;
    std::string parent_dir;
    std::string name;
    std::vector<std::unique_ptr<Watcher>> childs;

    void parse_childs() {
        auto dir = opendir(get_path().c_str());
        if (!dir) {
            throw std::runtime_error("Fail " + get_path());
        }

        dirent* file;
        while ((file = readdir(dir)) != nullptr) {
            if (std::string_view(file->d_name) == "." || std::string_view(file->d_name) == "..") {
                continue;
            }

            auto type_dir = (file->d_type == DT_DIR) ? DirType::Folder : DirType::File;
            childs.push_back(std::make_unique<Watcher>(file->d_name, get_path(), type_dir));
        }
        closedir(dir);
    }

public:
    Watcher(std::string name, std::string parent_dir, DirType type)
        : type(type), name(std::move(name)), parent_dir(std::move(parent_dir)) {
        if (type == DirType::Folder) {
            parse_childs();
        }
    }

    explicit Watcher(std::string name)
        : name(std::move(name)), parent_dir(".") {
        auto dir = opendir(get_path().c_str());

        if (!dir) {
            if (errno == ENOENT) {
                throw std::runtime_error(get_path() + " not existing");
            }
            type = DirType::File;
        } else {
            type = DirType::Folder;
            parse_childs();
        }
    }

    const std::string& get_name() const {
        return name;
    }

    const std::string get_path() const {
        return parent_dir + "/" + name;
    }

    const Watcher& operator[](const unsigned i) const {
        return *childs.at(i);
    }

    unsigned size() const {
        return (type == DirType::Folder) ? childs.size() : 0;
    }

    DirType get_type() const {
        return type;
    }

    class RecursiveWatcherIterator {
        std::queue<Watcher*> queue;

    public:
        RecursiveWatcherIterator() = default;

        explicit RecursiveWatcherIterator(Watcher* root) {
            if (root) {
                queue.push(root);
            }
        }

        std::string operator*() {
            while (queue.front()->type == DirType::Folder) {
                ++(*this);
            }
            return queue.front()->name;
        }

        RecursiveWatcherIterator& operator++() {
            auto current = queue.front();
            queue.pop();
            if (current->type == DirType::Folder) {
                for (auto& child : current->childs) {
                    queue.push(child.get());
                }
            }
            return *this;
        }

        bool operator!=(const RecursiveWatcherIterator& other) const {
            return !queue.empty();
        }
    };

    RecursiveWatcherIterator begin() {
        return RecursiveWatcherIterator{this};
    }

    RecursiveWatcherIterator end() {
        return RecursiveWatcherIterator{};
    }
};

#endif //DIRWATCH_H