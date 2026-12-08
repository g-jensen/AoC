import numpy as np
import re

def parse_pos(line):
	m = re.fullmatch(r"(\S+) is at (\d+),(\d+)", line)
	if m is None:
		return None
	return m.groups()

def parse_offset(line):
	m = re.fullmatch(r"(\S+) is ([+-]\d+),([+-]\d+) from (\S+)", line)
	if m is None:
		return None
	return m.groups()

def parse_between(line):
	m = re.fullmatch(r"(\S+) is between (\S+) and (\S+)", line)
	if m is None:
		return None
	return m.groups()

def add_label(labels, label, idx):
	if label in labels:
		return idx
	labels[label] = idx
	return idx+1

def index_labels(lines):
	idx = 0;
	labels = {}
	for line in lines:
		if not line:
			continue;
		p = parse_pos(line)
		if p:
			idx = add_label(labels,p[0],idx)
			continue
		p = parse_offset(line)
		if p:
			idx = add_label(labels,p[0],idx)
			idx = add_label(labels,p[3],idx)
			continue
		p = parse_between(line)
		if p:
			idx = add_label(labels,p[0],idx)
			idx = add_label(labels,p[1],idx)
			idx = add_label(labels,p[2],idx)
			continue
	return labels, idx

def line_to_eqs(line, labels, num_labels):
	x_lhs = np.zeros(num_labels, dtype=int)
	y_lhs = np.zeros(num_labels, dtype=int)
	p = parse_pos(line)
	if p:
		(label, x, y) = p
		x_lhs[labels[label]] = 1
		y_lhs[labels[label]] = 1
		return (x_lhs,x),(y_lhs,y)
	p = parse_offset(line)
	if p:
		(label_0, x, y, label_1) = p
		x_lhs[labels[label_0]] = 1
		x_lhs[labels[label_1]] = -1
		y_lhs[labels[label_0]] = 1
		y_lhs[labels[label_1]] = -1
		return (x_lhs,x),(y_lhs,y)
	p = parse_between(line)
	if p:
		(label_0, label_1, label_2) = p
		x_lhs[labels[label_0]] = 2
		x_lhs[labels[label_1]] = -1
		x_lhs[labels[label_2]] = -1
		y_lhs[labels[label_0]] = 2
		y_lhs[labels[label_1]] = -1
		y_lhs[labels[label_2]] = -1
		return (x_lhs,0),(y_lhs,0)

def main():
	with open("../inputs/07","r") as f:
		lines = f.read().split('\n')

	labels, num_labels = index_labels(lines)
	x_lhsides, x_rhsides = [], []
	y_lhsides, y_rhsides = [], []
	for line in lines:
		if not line:
			continue;
		eqs = line_to_eqs(line, labels, num_labels)
		(x_lhs,x_rhs),(y_lhs,y_rhs) = eqs 
		x_lhsides.append(x_lhs)
		x_rhsides.append(x_rhs)
		y_lhsides.append(y_lhs)
		y_rhsides.append(y_rhs)
	
	A = np.array(x_lhsides, dtype=int)
	b = np.array(x_rhsides, dtype=int)
	x, *_ = np.linalg.lstsq(A, b, rcond=None)
	A = np.array(y_lhsides, dtype=int)
	b = np.array(y_rhsides, dtype=int)
	y, *_ = np.linalg.lstsq(A, b, rcond=None)
	print(f"{int(x[labels["X"]])},{int(y[labels["X"]])}")

if __name__ == "__main__":
	main()
