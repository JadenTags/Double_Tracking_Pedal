import matplotlib.pyplot as plt

def graph(filename):
    with open(filename) as f:
        data = f.read().split(',')
        data.pop()
    
        x = [float(x) for x in data[0::2]]
        y = [float(y) for y in data[1::2]]

        plt.plot(x, y, 'ro')
        plt.xlabel("Frequency")
        plt.ylabel("Magnitude")
        plt.xlim(0, 20000)  
        plt.show()

        f.close()