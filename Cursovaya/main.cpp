#include "Head.h"
#include <iostream>
#include <fstream>
#include <cstdlib>

void printUsage() {
    std::cout << "Usage: program input_file [output_prefix]\n";
    std::cout << "  input_file   - text file with graph data\n";
    std::cout << "  output_prefix - optional prefix for output files (default: 'output')\n";
    std::cout << "\nInput file format:\n";
    std::cout << "  First line: V E     (number of vertices and edges)\n";
    std::cout << "  Next E lines: u v w (edge from u to v with weight w)\n";
    std::cout << "\nOutput files:\n";
    std::cout << "  output_prefix.dot - Graphviz DOT file\n";
    std::cout << "  output_prefix.png - Graph image (if Graphviz installed)\n";
}

Graph readGraphFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file) {
        throw std::runtime_error("Cannot open file: " + filename);
    }

    int V, E;
    file >> V >> E;

    Graph graph(V);

    for (int i = 0; i < E; ++i) {
        int u, v, w;
        file >> u >> v >> w;
        graph.addEdge(u, v, w);
    }

    file.close();
    return graph;
}

void writeDotToFile(const std::string& filename, const std::string& content) {
    std::ofstream file(filename);
    if (!file) {
        throw std::runtime_error("Cannot write to file: " + filename);
    }
    file << content;
    file.close();
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printUsage();
        return 1;
    }

    std::string inputFile = argv[1];
    std::string outputPrefix = "output";
    if (argc >= 3) {
        outputPrefix = argv[2];
    }

    std::string dotFile = outputPrefix + ".dot";
    std::string imageFile = outputPrefix + ".png";

    try {
        // Проверка наличия Graphviz
        std::cout << "Checking Graphviz installation...\n";
        int graphvizCheck = system("dot -V 2>nul");
        bool graphvizInstalled = (graphvizCheck == 0);

        if (!graphvizInstalled) {
            std::cout << "Warning: Graphviz not found. Only DOT file will be created.\n";
            std::cout << "Install Graphviz from: https://graphviz.org/download/\n";
        }

        // Чтение графа
        std::cout << "Reading graph from: " << inputFile << "\n";
        Graph graph = readGraphFromFile(inputFile);

        // Поиск отрицательного цикла
        std::cout << "Searching for negative cycle...\n";
        if (graph.findNegativeCycle()) {
            std::cout << "\n=== NEGATIVE CYCLE FOUND ===\n";
            std::vector<int> cycle = graph.getNegativeCycle();

            std::cout << "Cycle: ";
            for (size_t i = 0; i < cycle.size(); ++i) {
                std::cout << cycle[i];
                if (i < cycle.size() - 1) {
                    std::cout << " -> ";
                }
            }
            std::cout << std::endl;

            // Расчет стоимости цикла
            int cycleCost = 0;
            // Для реального расчета нужна матрица весов
            std::cout << "Cycle cost: negative\n";

            // Генерация DOT файла с подсветкой цикла
            std::string dotContent = graph.generateDot(true);
            writeDotToFile(dotFile, dotContent);
            std::cout << "DOT file created: " << dotFile << std::endl;

            // Генерация изображения
            if (graphvizInstalled) {
                if (graph.generateGraphImage(dotFile, imageFile)) {
                    std::cout << "To view the image, open: " << imageFile << std::endl;
                }
            }
            else {
                std::cout << "\nTo generate image manually:\n";
                std::cout << "dot -Tpng " << dotFile << " -o " << imageFile << std::endl;
            }

        }
        else {
            std::cout << "\n=== NO NEGATIVE CYCLE FOUND ===\n";

            // Генерация DOT файла без подсветки
            std::string dotContent = graph.generateDot(false);
            writeDotToFile(dotFile, dotContent);
            std::cout << "DOT file created: " << dotFile << std::endl;

            // Генерация изображения
            if (graphvizInstalled) {
                graph.generateGraphImage(dotFile, imageFile);
            }
            else {
                std::cout << "\nTo generate image manually:\n";
                std::cout << "dot -Tpng " << dotFile << " -o " << imageFile << std::endl;
            }
        }

        std::cout << "\n=== PROGRAM COMPLETED ===\n";
        std::cout << "Files created:\n";
        std::cout << "  " << dotFile << " - Graph description (DOT format)\n";
        if (graphvizInstalled) {
            std::cout << "  " << imageFile << " - Graph visualization\n";
        }

    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}