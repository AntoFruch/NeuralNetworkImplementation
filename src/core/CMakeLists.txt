include(FetchContent)

FetchContent_Declare(pugixml
        URL https://github.com/zeux/pugixml/releases/download/v1.15/pugixml-1.15.tar.gz
)
FetchContent_MakeAvailable(pugixml)


add_library(core
        Neuron.cpp
        Neuron.h
        defs.h
        Layer.cpp
        Layer.h
        NeuralNetwork.cpp
        NeuralNetwork.h
        NeuralNetworkBuilder.cpp
        NeuralNetworkBuilder.h
        XMLParsingException.cpp
        XMLParsingException.h
)
target_link_libraries(core PUBLIC pugixml)
target_include_directories(core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
